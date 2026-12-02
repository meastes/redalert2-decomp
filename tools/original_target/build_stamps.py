"""Post-link build stamps (user approval 2026-12-03; docs/DECISIONS.md "Post-link build stamps").

The original's build wrote the build number, the author and the build time into two 64-byte records after linking
(TibSun globals.cpp: "A post build step will stamp the build number into here."). The source defines the records as
the archive's unstamped placeholders; this step writes the fields from manifests/build_stamps.json, which holds each
value by meaning (a number, text, an ISO date and time) and never as bytes.

    stamp(data, address)   the bytes after the step, for DATA laid at ADDRESS (a compiled section or a part of
                           one): each record inside it must start with its marker and must not carry the stamped
                           values already (source with the stamp in it is refused); records outside are untouched
    place(...)             the build's step: writes every record's fields into the scaffold's copy of the image
                           after proving they equal the original there; returns the receipts
    ranges(doc)            [(start, end)] of the whole records, the data measure's "Post-link build stamps" kind

The data duplicate checks (verify_manifest.defined_data_duplicate, relocated_data_duplicate) compare a compiled
section after stamp(): source placeholder, then stamp, then the original's bytes. Nothing is credited to .text,
acceptance or the data measure.
"""
import datetime
import hashlib
import json
import struct
from pathlib import Path

REPOSITORY = Path(__file__).resolve().parents[2]
MANIFEST = REPOSITORY / 'manifests/build_stamps.json'
FILETIME_EPOCH = datetime.datetime(1601, 1, 1)
_cache = {}


def require(condition, message):
    if not condition:
        raise SystemExit('build stamps: ' + message)


def field_bytes(field):
    """The bytes the step writes for one field, from its meaning-level value."""
    kind, value = field['type'], field['value']
    if kind == 'uint32':
        require(isinstance(value, int) and 0 <= value < 1 << 32, '%s: not a 32-bit number' % field['name'])
        return struct.pack('<I', value)
    if kind == 'cstring':
        require(isinstance(value, str) and value.isprintable() and value.isascii(), '%s: not ASCII text' % field['name'])
        return value.encode('ascii') + b'\0'
    if kind == 'filetime':
        moment = datetime.datetime.fromisoformat(value)
        require(moment.tzinfo is None, '%s: the stamp is local wall-clock time, no zone' % field['name'])
        delta = moment - FILETIME_EPOCH
        ticks = (delta.days * 86400 + delta.seconds) * 10 ** 7 + delta.microseconds * 10
        return struct.pack('<Q', ticks)
    raise SystemExit('build stamps: %s: unknown field type %s' % (field['name'], kind))


def load(path=MANIFEST):
    """The manifest, checked: records whole, markers ahead of the fields, fields inside their record and apart."""
    key = str(path)
    if key in _cache:
        return _cache[key]
    if not Path(path).exists():
        _cache[key] = None
        return None
    doc = json.loads(Path(path).read_text())
    require(doc.get('schema') == 'original-target-build-stamps-v1', 'unsupported manifest schema')
    for record in doc['records']:
        marker = record['marker'].encode('ascii')
        spans = sorted((f['offset'], f['offset'] + len(field_bytes(f))) for f in record['fields'])
        require(spans and len(marker) <= spans[0][0], '%s: the marker overlaps a field' % record['name'])
        require(spans[-1][1] <= record['size'], '%s: a field runs past the record' % record['name'])
        require(all(a[1] <= b[0] for a, b in zip(spans, spans[1:])), '%s: fields overlap' % record['name'])
        require(all(f.get('meaning') for f in record['fields']), '%s: every field states its meaning' % record['name'])
    _cache[key] = doc
    return doc


def ranges(doc=None):
    doc = load() if doc is None else doc
    if not doc:
        return []
    return [(int(r['address'], 16), int(r['address'], 16) + r['size']) for r in doc['records']]


def stamp(data, address, doc=None):
    """DATA (laid at ADDRESS) after the step; unchanged when no record lies in it. Raises ValueError for a record
    cut by the data's ends, a missing marker, or a placeholder that already holds the stamped values."""
    doc = load() if doc is None else doc
    if not doc:
        return bytes(data)
    out, end = bytearray(data), address + len(data)
    for record in doc['records']:
        start = int(record['address'], 16)
        if start + record['size'] <= address or end <= start:
            continue
        if start < address or end < start + record['size']:
            raise ValueError('build stamp %s is cut by the data at %08x' % (record['name'], address))
        at = start - address
        marker = record['marker'].encode('ascii')
        if bytes(out[at:at + len(marker)]) != marker:
            raise ValueError('build stamp %s: no marker at %08x' % (record['name'], start))
        written = [(at + f['offset'], field_bytes(f)) for f in record['fields']]
        if all(bytes(out[o:o + len(b)]) == b for o, b in written):
            raise ValueError('build stamp %s: the source already holds the stamped values' % record['name'])
        for offset, value in written:
            out[offset:offset + len(value)] = value
    return bytes(out)


def inputs(doc):
    return [MANIFEST, Path(__file__)] if doc else []


def place(doc, original, scaffold, pe):
    """The build's step: write every record's fields into the scaffold section that holds it, each equal to the
    original there (the record's other bytes are the scaffold's copy, which the data duplicate check proves from the
    compiled placeholder). Returns the receipts."""
    if not doc:
        return []
    base = pe.OPTIONAL_HEADER.ImageBase
    receipts = []
    for record in doc['records']:
        start = int(record['address'], 16)
        section = next(s for s in pe.sections if s.VirtualAddress <= start - base < s.VirtualAddress + s.SizeOfRawData)
        path = Path(scaffold) / (section.Name.rstrip(b'\0').decode() + '.bin')
        image = bytearray(path.read_bytes())
        offset = start - base - section.VirtualAddress
        require(offset + record['size'] <= len(image), '%s: record outside the raw section' % record['name'])
        written = 0
        for field in record['fields']:
            value = field_bytes(field)
            at = start + field['offset']
            require(value == original(at, len(value)), '%s.%s differs from the original at %08x' % (
                record['name'], field['name'], at))
            image[offset + field['offset']:offset + field['offset'] + len(value)] = value
            written += len(value)
        path.write_bytes(bytes(image))
        receipts.append(dict(name=record['name'], range=['%08x' % start, '%08x' % (start + record['size'])],
                             bytes=record['size'], field_bytes=written, fields=[f['name'] for f in record['fields']],
                             sha256=hashlib.sha256(original(start, record['size'])).hexdigest()))
    return receipts
