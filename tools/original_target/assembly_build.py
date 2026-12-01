"""Link-time side of the handwritten-assembly ledger: re-assemble the adopted sources
with the pinned MASM, take each manifest row's procedure bytes, patch the recorded
relocation values and prove them equal to the original before placement. Rows of the
revised, binary-derived category (assembly_tools.REVISED_ALLOWLIST; user decision
2026-11-24) are audited (assembly_tools.validate_manifest) and proved the same way,
and their receipts carry their own credit.

Module data (owner ruling 2026-12-01, lane O223): an archive module's initialised data section is placed over the
scaffold's copy, under the rules compiled units' data sections meet (verify_manifest.defined_data_duplicate), when
(a) accepted evidence binds it: the relocations of this build's placed procedures of the same module (proven equal to
the original, so their resolved values are the original's) and the accepted rows' references by the symbol's own
name; (b) every named symbol of the section is bound and all bindings put the section at one original address;
(c) the section has no relocations and lies whole in the raw part of one initialised, non-code original section;
(d) every byte equals the original there. The whole section or nothing: no masks, no partial credit. A section that
fails stays the scaffold's (the original's) bytes and is recorded as refused with the reason and, per bound address,
its first differing byte. Revised (binary-derived) sources never place data: that category is procedures only."""
import json
import struct
from pathlib import Path

import assembly_tools as AT
import tree

REPOSITORY = AT.REPOSITORY
MANIFEST = REPOSITORY / tree.ASSEMBLY            # the tree's ledger (manifests/assembly.json in the rebuild)


def require(condition, message):
    if not condition:
        raise SystemExit('assembly ledger: ' + message)


def revised_sources(doc):
    return list((doc.get('revised') or {}).get('sources', []))


def load(config, pinned=None):
    if not MANIFEST.exists():
        return None
    doc = json.loads(MANIFEST.read_text())
    require(doc.get('schema') == 'original-target-assembly-v1', 'unsupported manifest schema')
    found = AT.check_assembler(config, pinned)
    require(all(found[k] == doc['assembler'][k] for k in ('ML.EXE', 'ML.ERR')), 'assembler differs from the manifest')
    for source in doc['sources'] + revised_sources(doc):
        require((REPOSITORY / source).exists(), 'missing source %s' % source)
    AT.validate_manifest(doc, REPOSITORY)
    for include, digest in doc.get('includes', {}).items():
        require((REPOSITORY / include).exists() and AT.sha((REPOSITORY / include).read_bytes()) == digest, 'include changed: %s' % include)
    return doc


def assemble(config, assembly, destination):
    """{source: object path} for both categories' sources, assembled once per build."""
    if not assembly:
        return {}
    return AT.assemble_ledger(config, assembly['sources'], revised_sources(assembly), Path(destination) / 'assemble')


def parts(config, audit, assembly, destination, accepted=(), objects=None):
    if not assembly:
        return [], []
    if objects is None:
        objects = assemble(config, assembly, destination)
    parsed = {source: AT.read_object(obj.read_bytes()) for source, obj in objects.items()}
    extents = sorted((r['entry'], r['entry'] + r['full_extent_bytes']) for r in accepted)
    parts, receipts, superseded = [], [], []
    for row in sorted(assembly['regions'], key=lambda r: int(r['entry'], 16)):
        entry = int(row['entry'], 16)
        if any(a < entry + row['bytes'] and entry < b for a, b in extents):
            superseded.append(dict(entry=entry, bytes=row['bytes'], symbol=row['symbol'], reason='covered by an accepted source region'))
            continue
        require(AT.sha((REPOSITORY / row['source']).read_bytes()) == row['source_sha256'], 'source changed: %s' % row['source'])
        symbols, sections = parsed[row['source']]
        sec = sections[row['section_index']]
        require(sec is not None and sec['name'] == row['section'], 'section %s missing in %s' % (row['section'], row['source']))
        start = row['section_offset']
        data = bytearray(sec['raw'][start:start + row['bytes']])
        require(len(data) == row['bytes'], 'procedure %s shorter than the manifest' % row['symbol'])
        for relocation in row['relocations']:
            struct.pack_into('<I', data, relocation['offset'], relocation['resolved'])
        require(AT.sha(data) == row['sha256'] and bytes(data) == audit.original(entry, len(data)),
                'procedure %s differs from the original at %08x' % (row['symbol'], entry))
        parts.append(('.text$%08x' % entry, bytes(data)))
        receipts.append(dict(entry=entry, bytes=len(data), source=row['source'], symbol=row['symbol'], section=row['section'],
                             transferred_sha256=row['sha256'],
                             credit='handwritten assembly, revised (binary-derived lines)' if row.get('revised')
                             else 'handwritten assembly'))
    if superseded:
        receipts.append(dict(superseded_by_accepted_source=superseded))
    return parts, receipts


DATA_CREDIT = 'handwritten assembly data (archive text)'


def is_initialised_data(section):
    return bool(section['size'] and section['flags'] & 0x40 and not section['flags'] & 0xa0
                and not section['name'].startswith(('.debug', '.drectve')))


def data_bindings(coff, index, rows, code_sections, references):
    """{name: {section base}} for the data section INDEX of one module: from each DIR32 relocation of a placed
    procedure row whose target lies in the section (resolved value less the stored addend and the target's offset;
    the section symbol binds the base itself), and from the accepted references naming a symbol of the section."""
    import struct as _struct
    bound = {}
    for row in rows:
        section = code_sections[row['section_index']]
        relocs = {offset: (symbol, kind) for offset, symbol, kind in section['relocs']}
        for relocation in row['relocations']:
            at = row['section_offset'] + relocation['offset']
            if at not in relocs:
                continue
            symbol, kind = relocs[at]
            target = coff.symbols[symbol]
            if target['section'] != index or kind != 6:
                continue
            addend = _struct.unpack_from('<I', section['data'], at)[0]
            bound.setdefault(target['name'], set()).add((relocation['resolved'] - addend - target['value']) & 0xffffffff)
    for symbol in coff.symbols.values():
        if symbol['section'] == index and not symbol['name'].startswith('.') and symbol['name'] in references:
            for address in references[symbol['name']]:
                bound.setdefault(symbol['name'], set()).add(address - symbol['value'])
    return bound


def first_difference(data, original_bytes, base):
    """Address of the first byte that differs, or None."""
    for offset, (a, b) in enumerate(zip(data, original_bytes)):
        if a != b:
            return base + offset
    return None if len(data) == len(original_bytes) else base + min(len(data), len(original_bytes))


def prove_data(source, coff, rows, references, original, raw_extents, taken=()):
    """Decide every data section of one archive module: ([placed], [refused]) receipts. ORIGINAL(va, n) reads the
    original image; RAW_EXTENTS [(start, end)] are the raw parts of its initialised non-code sections; TAKEN ranges
    already placed by another data module (generated or assembly) are refused, never placed twice."""
    placed, refused = [], []
    code_sections = coff.sections
    for index, section in enumerate(coff.sections, 1):
        if section['flags'] & 0x20 or not section['size'] or section['name'].startswith(('.debug', '.drectve')):
            continue
        named = sorted((s['value'], s['name']) for s in coff.symbols.values()
                       if s['section'] == index and not s['name'].startswith('.') and s['storage'] in (2, 3))
        record = dict(source=source, section=section['name'], bytes=section['size'], symbols=[n for _, n in named])

        def refuse(reason, **extra):
            refused.append(dict(record, reason=reason, **extra))
        if not is_initialised_data(section):
            refuse('uninitialised section: no file bytes to compare')
            continue
        bound = data_bindings(coff, index, rows, code_sections, references)
        data = bytes(section['data'])
        bases = sorted({b for v in bound.values() for b in v})
        bindings = {'%08x' % b: sorted(n for n, v in bound.items() if b in v) for b in bases}
        differences = {}
        for b in bases:
            try:
                there = original(b, len(data)) or b''
            except Exception:                   # outside the image
                there = b''
            d = first_difference(data, there, b)
            differences['%08x' % b] = None if d is None else '%08x' % d
        reasons = []
        if section['relocs']:
            reasons.append('data with relocations')
        if not bound:
            reasons.append('no accepted reference binds the section')
        unbound = [n for _, n in named if n not in bound]
        if unbound:
            reasons.append('named symbols not bound by an accepted reference: %s' % ', '.join(unbound))
        if len(bases) > 1:
            reasons.append('symbols bind the section at several addresses')
        if len(bases) == 1:
            start = bases[0]
            if not any(lo <= start and start + len(data) <= hi for lo, hi in raw_extents):
                reasons.append('bound outside the raw part of an initialised non-code section')
            elif any(lo < start + len(data) and start < hi for lo, hi in taken):
                reasons.append('overlaps data already placed')
            if differences['%08x' % start] is not None:
                reasons.append('bytes differ from the original')
        elif any(d is not None for d in differences.values()):
            reasons.append('bytes differ from the original at %s' % ', '.join(
                b for b, d in differences.items() if d is not None))
        if reasons:
            refuse('; '.join(reasons), bindings=bindings, first_difference=differences)
        else:
            placed.append(dict(record, range=['%08x' % bases[0], '%08x' % (bases[0] + len(data))],
                               sha256=AT.sha(data), bound_symbols=sorted(bound), credit=DATA_CREDIT,
                               data=data))
    return placed, refused


def place_data(config, audit, assembly, objects, receipts, accepted, destination, scaffold, taken=()):
    """Prove and place the archive modules' data sections over the scaffold (module docstring). RECEIPTS: this
    build's placed procedure receipts (only their rows bind). Returns (placed, refused) receipts, bytes left out."""
    if not assembly:
        return [], []
    from coff import Coff
    pe = audit.pe
    base = pe.OPTIONAL_HEADER.ImageBase
    references = {}
    for row in accepted:
        for name, address in (row.get('references') or {}).items():
            if isinstance(address, int):
                references.setdefault(name, set()).add(address)
    raw_extents = [(base + s.VirtualAddress, base + s.VirtualAddress + min(s.SizeOfRawData, s.Misc_VirtualSize))
                   for s in pe.sections if s.Characteristics & 0x40 and not s.Characteristics & 0x20000020]
    placed_entries = {(r['source'], r['symbol']) for r in receipts if 'entry' in r}
    taken = list(taken)
    placed_all, refused_all = [], []
    for source in assembly['sources']:              # archive text only: the revised category places procedures
        coff = Coff(Path(objects[source]).read_bytes())
        rows = [r for r in assembly['regions'] if r['source'] == source and (source, r['symbol']) in placed_entries]
        placed, refused = prove_data(source, coff, rows, references, audit.original, raw_extents, taken)
        for item in placed:
            start, end = (int(x, 16) for x in item['range'])
            section = next(s for s in pe.sections if s.VirtualAddress <= start - base < s.VirtualAddress + s.SizeOfRawData)
            path = Path(scaffold) / (section.Name.rstrip(b'\0').decode() + '.bin')
            image = bytearray(path.read_bytes())
            offset = start - base - section.VirtualAddress
            data = item.pop('data')
            require(offset + len(data) <= len(image), 'data of %s outside the raw section' % source)
            image[offset:offset + len(data)] = data
            path.write_bytes(bytes(image))
            taken.append((start, end))
        placed_all += placed
        refused_all += refused
    return placed_all, refused_all
