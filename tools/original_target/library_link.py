#!/usr/bin/env python3
"""Generate the library manifest: archive sections of the C runtime and support
libraries that the build links in place of original-byte scaffold.

Each row names an archive (pinned by SHA-256), a member, a code section and the
relocation values read from the original image at that section's address; the
member bytes with those values patched in must equal the original bytes exactly
(checked here and again by build.py before linking). Identity comes from
library_identity.py (relocation sites masked, longest first, non-overlapping);
sections that overlap an accepted source region are left out and listed, so the
catalog stays authoritative for what it already covers.

The tree's ledger is manifests/library.json (since 2026-11-26, lane O96, menu R1; the
pattern of manifests/assembly.json): src-final's ledger manifests/original_target/library.json
stays frozen as evidence, and the tree's copy is regenerated against the tree's catalog
(manifests/catalog). Short sections that no byte search can place (fewer than 10 fixed
bytes) enter through the ledger's `identified` list: one row per section with its evidence
(a relocation resolving to the ledger's placement of the named symbol or to the named import's
IAT slot, a data or call reference, or the member's object order), re-verified at each
regeneration; an `identified` row replaces a searched row at the same address.

This is identified library code: its own ledger category, never source credit.

    python3 tools/original_target/library_link.py --write          # manifests/library.json
    python3 tools/original_target/library_link.py                  # report only
"""
import argparse
import json
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import library_identity as LI  # noqa: E402
from common import sha  # noqa: E402

REPOSITORY = Path(__file__).resolve().parents[2]
MANIFEST = REPOSITORY / 'manifests/library.json'                     # the tree's ledger
FROZEN = REPOSITORY / 'manifests/original_target/library.json'       # src-final's ledger (frozen evidence)
CATALOG = REPOSITORY / 'manifests/catalog'                           # the tree's catalog
TOOLCHAIN = REPOSITORY / 'private/original-target-20261020/toolchain'
# Priority order: the original links Service Pack 3's LIBCMT (tzset.obj identity,
# OPEN_MISSES "Library identity" 2026-11-07); RTM LIBCMT only for members SP3
# did not change in a way that matters; COMSUPP has no SP3 update.
DEFAULT_ARCHIVES = [('LIBCMT.LIB', 'VC6 SP3', TOOLCHAIN / 'media-sp3/VC98/LIB/LIBCMT.LIB'),
                    ('LIBCMT.LIB', 'VC6 RTM', TOOLCHAIN / 'media/VC98/LIB/LIBCMT.LIB'),
                    ('COMSUPP.LIB', 'VC6 RTM', TOOLCHAIN / 'media/VC98/LIB/COMSUPP.LIB')]
REL_WIDTH = {0x06: 4, 0x07: 4, 0x14: 4}


def archive_sections(path):
    """Every code section of every member, with its relocation list (offset, type, symbol)
    and the member's position in the archive (import libraries repeat member names)."""
    out = []
    for position, (member, obj) in enumerate(LI.archive_members(path)):
        index = 0
        for sname, raw, relocs, syms, rtypes in coff_sections_with_types(obj):
            out.append(dict(member=member.split('\\')[-1], member_index=position, section_index=index, section=sname,
                            raw=raw, relocs=rtypes, mask=LI.masked(raw, relocs), symbols=syms))
            index += 1
    return out


def coff_sections_with_types(obj):
    """Like library_identity.coff_code_sections but also returns (offset, type) pairs."""
    if len(obj) < 20:
        return []
    machine, nsec, _ts, symptr, nsyms, optsize, _chars = struct.unpack_from('<HHIIIHH', obj, 0)
    if machine != 0x14C:
        return []
    strtab = obj[symptr + nsyms * 18:]

    def symname(raw):
        if raw[:4] == b'\0\0\0\0':
            off = struct.unpack_from('<I', raw, 4)[0]
            end = strtab.find(b'\0', off)
            return strtab[off:end if end >= 0 else None].decode('latin-1')
        return raw.rstrip(b'\0').decode('latin-1')

    symbols = []                                  # indexed by symbol table position (aux entries padded)
    i = 0
    while i < nsyms:
        raw = obj[symptr + i * 18: symptr + (i + 1) * 18]
        value, secnum, _type, sclass, naux = struct.unpack_from('<IhHBB', raw, 8)
        symbols.append((symname(raw[:8]), value, secnum, sclass))
        symbols.extend([('', 0, 0, 0)] * naux)
        i += 1 + naux
    out = []
    shdr = 20 + optsize
    for s in range(nsec):
        h = obj[shdr + s * 40: shdr + (s + 1) * 40]
        sname = h[:8].rstrip(b'\0').decode('latin-1')
        _vs, _va, rawsize, rawptr, relptr, _ln, nrel, _nl, chars = struct.unpack_from('<IIIIIIHHI', h, 8)
        if not (chars & LI.IMAGE_SCN_CNT_CODE) or rawsize == 0 or rawptr == 0:
            continue
        raw = obj[rawptr:rawptr + rawsize]
        rtypes = [(va, rtype, symbols[symidx][0] if symidx < len(symbols) else '')
                  for va, symidx, rtype in (struct.unpack_from('<IIH', obj, relptr + r * 10) for r in range(nrel))]
        relocs = [(va, LI.REL_SIZES.get(rtype, 4)) for va, rtype, _name in rtypes]
        defined = [n for n, v, sec, cls in symbols if sec == s + 1 and cls == 2 and v == 0] or \
                  [n for n, v, sec, cls in symbols if sec == s + 1 and cls == 2]
        out.append((sname, raw, relocs, defined, rtypes))
    return out


def accepted_extents():
    sys.path.insert(0, str(REPOSITORY / 'tools/original_target'))
    import catalog_io
    cat = catalog_io.load(CATALOG, references=False)
    return sorted((r['entry'], r['entry'] + r['full_extent_bytes'], r.get('symbol') or '') for r in cat['regions'])


def place(text, base, lo, hi, archives, boundaries=frozenset()):
    """Non-overlapping placement, longest section first, earlier archive first on ties."""
    import re
    taken = bytearray(len(text))
    rows = []
    for order, (name, role, path, sections) in enumerate(archives):
        for s in sections:
            s['order'] = order; s['archive'] = name; s['role'] = role; s['archive_sha256'] = sha(path.read_bytes())
    allsec = [s for a in archives for s in a[3]]
    deferred = {}
    for s in sorted(allsec, key=lambda s: (-len(s['raw']), s['order'])):
        fixed = sum(s['mask'])
        if fixed < 10:
            continue
        n = len(s['raw'])
        rx = LI.pattern(s['raw'], s['mask'])
        hits = [m.start() for m in re.finditer(rx, text, re.S)]
        free = [h for h in hits if lo <= base + h < hi and not any(taken[h:h + n])]
        if not free:
            continue
        if len(free) > 1 and fixed < 24:
            deferred.setdefault((s['raw'], s['mask']), []).append(s)     # identical short sections: second pass
            continue
        for h in free:
            taken[h:h + n] = b'\1' * n
            rows.append((base + h, s))
    # Second pass (after codex4 r171): a member's sections are laid out in object order, so
    # unplaced sections between two placed neighbours of the same member, whose lengths
    # exactly fill the gap, are placed by position and checked with relocation sites
    # masked. This reaches the 5-33 byte thunks and stubs no byte search can place.
    by_member = {}
    for va, s in rows:
        by_member.setdefault((s['order'], s['member_index']), []).append((va, s))
    sections_by_member = {}
    for s in allsec:
        sections_by_member.setdefault((s['order'], s['member_index']), {})[s['section_index']] = s
    for key, placed in by_member.items():
        placed.sort()
        members = sections_by_member.get(key, {})
        for (va1, s1), (va2, s2) in zip(placed, placed[1:]):
            if s2['section_index'] <= s1['section_index'] + 1:
                continue
            between = [members[i] for i in range(s1['section_index'] + 1, s2['section_index']) if i in members]
            if len(between) != s2['section_index'] - s1['section_index'] - 1:
                continue
            start, stop = va1 + len(s1['raw']), va2
            if sum(len(s['raw']) for s in between) != stop - start:
                continue
            pos = start; ok = True; run = []
            for s in between:
                n = len(s['raw']); off = pos - base
                if any(taken[off:off + n]) or any(b for b, m in zip(text[off:off + n], s['mask']) if m and b != s['raw'][off - (pos - base)] and False):
                    ok = False; break
                if any(m and text[off + k] != s['raw'][k] for k, m in enumerate(s['mask'])):
                    ok = False; break
                run.append((pos, s)); pos += n
            if not ok:
                continue
            for pos, s in run:
                n = len(s['raw']); taken[pos - base:pos - base + n] = b'\1' * n
                rows.append((pos, dict(s, assignment='by position between placed sections of the member')))
    # Third pass: a group of byte-identical sections (the same deleting destructor
    # emitted for several classes, two copies of a helper) whose free hits are no more
    # numerous than the sections is assigned in address order to the sections in
    # archive/member/section order; bytes and member provenance are exact, only the
    # symbol naming each copy follows the linker's emission order.
    for (raw, mask), group in deferred.items():
        n = len(raw)
        rx = LI.pattern(raw, mask)
        free = [m.start() for m in re.finditer(rx, text, re.S) if lo <= base + m.start() < hi and not any(taken[m.start():m.start() + n])]
        group = sorted(group, key=lambda s: (s['order'], s['member_index'], s['section_index']))
        if not free or len(free) > len(group):
            continue
        for h, s in zip(sorted(free), group):
            taken[h:h + n] = b'\1' * n
            s = dict(s, assignment='by order among %d identical sections' % len(group))
            rows.append((base + h, s))
    # Fourth pass (Scout1244): the unplaced sections that follow a member's last placed
    # section, in object order, are laid out consecutively after it when every one of
    # them matches with relocation sites masked, none overlaps a placed byte, and the
    # run ends exactly at a known boundary (a placed library byte, an accepted source
    # region or an inventory function entry). Same layout evidence as the second pass,
    # for the member's tail instead of a gap between two placed sections.
    by_member = {}
    for va, s in rows:
        by_member.setdefault((s['order'], s['member_index']), []).append((va, s))
    for key, placed in by_member.items():
        placed.sort(key=lambda t: t[0])
        members = sections_by_member.get(key, {})
        va1, s1 = max(placed, key=lambda t: t[1]['section_index'])
        if va1 != placed[-1][0]:
            continue                                   # object order and address order disagree
        rest = [members[i] for i in sorted(members) if i > s1['section_index']]
        if not rest:
            continue
        pos = va1 + len(s1['raw']); run = []; ok = True
        for s in rest:
            n = len(s['raw']); off = pos - base
            if base + off + n > base + len(text) or any(taken[off:off + n]) or \
               any(m and text[off + k] != s['raw'][k] for k, m in enumerate(s['mask'])):
                ok = False; break
            if n == 6 and s['raw'][:2] == b'\xff\x25':
                ok = False; break                      # indistinguishable from a linker import thunk: left to that pass
            run.append((pos, s)); pos += n
        if not ok or not (pos in boundaries or taken[pos - base]):
            continue
        for p, s in run:
            n = len(s['raw']); taken[p - base:p - base + n] = b'\1' * n
            rows.append((p, dict(s, assignment='by position after the last placed section of the member')))
    rows.sort(key=lambda t: t[0])
    return rows


IMPORT_LIB_DIR = TOOLCHAIN / 'media/VC98/LIB'


def import_name_matches(symbol, name):
    """`__imp__GetTickCount@4` / `__imp__wsprintfA` / `__imp_Name` name the PE import `name`."""
    if not symbol.startswith('__imp_'):
        return False
    s = symbol[6:]
    if s.startswith('_'):
        s = s[1:]
    if '@' in s:
        s = s[:s.index('@')]
    return s == name


def short_imports(path):
    """[(position, symbol, import name, dll)] for the short-format import objects of an
    import library (IMPORT_OBJECT_HEADER: sig 0,0xFFFF; the linker synthesizes the
    `jmp dword ptr [__imp_X]` thunk for these itself)."""
    out = []
    for position, (member, obj) in enumerate(LI.archive_members(path)):
        if len(obj) < 22 or struct.unpack_from('<HH', obj, 0) != (0, 0xFFFF):
            continue
        ordinal_or_hint = struct.unpack_from('<H', obj, 16)[0]
        flags = struct.unpack_from('<H', obj, 18)[0]
        name_type = (flags >> 2) & 7
        strings = obj[20:].split(b'\0')
        symbol = strings[0].decode('latin-1'); dll = strings[1].decode('latin-1') if len(strings) > 1 else ''
        imported = symbol
        if name_type == 0:                        # IMPORT_OBJECT_ORDINAL: the PE names it #N
            imported = '#%d' % ordinal_or_hint
        else:
            if name_type in (2, 3):               # NOPREFIX / UNDECORATE
                imported = imported.lstrip('_@?')
            if name_type == 3 and '@' in imported:
                imported = imported[:imported.index('@')]
        out.append((position, symbol, imported, dll))
    return out


def import_thunks(text, base, executable, covered, accepted):
    """Linker import thunks `jmp dword ptr [IAT slot]`: identified by the import the slot
    names, against the VC98 import library of that DLL (the member whose 6-byte code
    section relocates against `__imp_<name>`)."""
    import pefile
    pe = pefile.PE(str(executable), fast_load=True)
    pe.parse_data_directories()
    iat = {}
    for entry in pe.DIRECTORY_ENTRY_IMPORT:
        for imp in entry.imports:
            iat[imp.address] = (entry.dll.decode().upper(), (imp.name or b'').decode() or '#%d' % imp.ordinal)
    libraries = {}
    rows, skipped = [], []
    for off in range(len(text) - 6):
        if text[off] != 0xFF or text[off + 1] != 0x25:
            continue
        slot = struct.unpack_from('<I', text, off + 2)[0]
        if slot not in iat:
            continue
        va = base + off
        # A lone `jmp [IAT]` inside game code can be a compiled tail call (MSTimerClass::operator long
        # is one); only runs of thunks, or thunks in the library/tail bands, are linker output.
        def is_thunk(o):
            return 0 <= o < len(text) - 6 and text[o] == 0xFF and text[o + 1] == 0x25 and struct.unpack_from('<I', text, o + 2)[0] in iat
        if va < 0x781000 and not (is_thunk(off - 6) or is_thunk(off + 6)):
            skipped.append(dict(entry='%08x' % va, bytes=6, reason='isolated jmp [IAT] in game code: left to the catalog (compiled tail call?)'))
            continue
        if any(covered[off:off + 6]) or any(a < va + 6 and va < b for a, b, _ in accepted):
            continue
        dll, name = iat[slot]
        libname = dll.replace('.DLL', '.LIB')
        path = IMPORT_LIB_DIR / libname
        if not path.exists():
            skipped.append(dict(entry='%08x' % va, bytes=6, reason='import library %s not on the VC98 disc (%s!%s)' % (libname, dll, name)))
            continue
        if libname not in libraries:
            libraries[libname] = (path, sha(path.read_bytes()), archive_sections(path), short_imports(path))
        _, digest, sections, shorts = libraries[libname]
        original = text[off:off + 6]
        candidates = [x for x in sections if len(x['raw']) == 6 and x['raw'][:2] == b'\xff\x25'
                      and any(import_name_matches(sym, name) for _, _, sym in x['relocs'])]
        if len(candidates) == 1:                  # long-format import library: the thunk is a member section
            x = candidates[0]
            patched = bytearray(x['raw']); struct.pack_into('<I', patched, 2, slot)
            if bytes(patched) != original:
                skipped.append(dict(entry='%08x' % va, bytes=6, reason='patched thunk differs from original')); continue
            row = dict(member=x['member'], member_index=x['member_index'], section_index=x['section_index'], section=x['section'],
                       symbols=[sym for _, _, sym in x['relocs']][:2], kind='import-library-section')
        else:                                     # short-format import object: the linker synthesizes the thunk
            found = [t for t in shorts if t[2] == name]
            if len(found) != 1 or original != b'\xff\x25' + struct.pack('<I', slot):
                def undecorated(symbol):
                    s = symbol.lstrip('_@?'); return s[:s.index('@')] if '@' in s else s
                other = [t for t in shorts if undecorated(t[1]) == name.lstrip('#') or (name.startswith('#') and False)]
                reason = ('%d short import objects of %s name %s' % (len(found), libname, name) if not other else
                          'import convention differs: the VC98 %s imports %s as %s, the original by %s; linked against another %s' % (
                              libname, other[0][1], other[0][2], 'name' if not name.startswith('#') else 'ordinal', libname))
                skipped.append(dict(entry='%08x' % va, bytes=6, reason=reason)); continue
            position, symbol, _imported, _dll = found[0]
            row = dict(member='short import object', member_index=position, section_index=-1, section='(linker thunk)',
                       symbols=[symbol], kind='linker-import-thunk')
        covered[off:off + 6] = b'\1' * 6
        row.update(entry='%08x' % va, bytes=6, archive=libname, archive_role='VC6 RTM import library', archive_sha256=digest,
                   relocations=[dict(offset=2, type=6, resolved=slot)], sha256=sha(original), import_=dll + '!' + name)
        rows.append(row)
    return rows, skipped, {k: (v[0], v[1]) for k, v in libraries.items()}


def identified_rows(text, base, executable, archives, rows, identified):
    """Ledger rows for the `identified` list ({entry, archive_role, member, section_index, evidence}): each
    section's bytes must equal the original with relocation sites patched, every relocation against an import
    must hold that import's IAT slot, and every relocation against a symbol the ledger places must resolve to
    one of its placed addresses (a call or jump target, or the absolute address). Refuses otherwise."""
    import pefile
    pe = pefile.PE(str(executable), fast_load=True)
    pe.parse_data_directories()
    iat = {imp.address: (imp.name or b'').decode() for entry in pe.DIRECTORY_ENTRY_IMPORT for imp in entry.imports}
    placed = {}
    for r in rows:
        for symbol in r['symbols']:
            placed.setdefault(symbol, set()).add(int(r['entry'], 16))
    out = []
    for item in identified:
        entry = int(item['entry'], 16)
        found = [(name, role, path, s) for name, role, path, sections in archives if role == item['archive_role']
                 for s in sections if s['member'] == item['member'] and s['section_index'] == item['section_index']]
        if len(found) != 1:
            raise SystemExit('identified %s: no single section %s #%d in %s' % (item['entry'], item['member'],
                                                                                 item['section_index'], item['archive_role']))
        name, role, path, s = found[0]
        n = len(s['raw']); off = entry - base
        original = text[off:off + n]
        patched = bytearray(s['raw']); relocations = []
        for roff, rtype, symbol in s['relocs']:
            width = REL_WIDTH.get(rtype)
            if width is None or roff + width > n:
                raise SystemExit('identified %s: relocation type %d unsupported' % (item['entry'], rtype))
            value = struct.unpack_from('<I', original, roff)[0]
            struct.pack_into('<I', patched, roff, value)
            relocations.append(dict(offset=roff, type=rtype, resolved=value))
            target = (entry + roff + 4 + value) & 0xFFFFFFFF if rtype == 0x14 else value
            if symbol.startswith('__imp_'):
                if not import_name_matches(symbol, iat.get(value, '')):
                    raise SystemExit('identified %s: %s does not hold the IAT slot of its import' % (item['entry'], symbol))
            elif symbol in placed and target not in placed[symbol]:
                raise SystemExit('identified %s: %s resolves to %08x, the ledger places it elsewhere' % (
                    item['entry'], symbol, target))
        if bytes(patched) != original:
            raise SystemExit('identified %s: patched member differs from the original' % item['entry'])
        out.append(dict(entry='%08x' % entry, bytes=n, archive=name, archive_role=role, archive_sha256=sha(path.read_bytes()),
                        member=s['member'], member_index=s['member_index'], section_index=s['section_index'],
                        assignment='identified: ' + item['evidence'], section=s['section'], symbols=s['symbols'][:8],
                        relocations=relocations, sha256=sha(original)))
    return out


UUID_ARCHIVE = ('UUID.LIB', 'VC6 RTM', TOOLCHAIN / 'media/VC98/LIB/UUID.LIB')
DATA_RELOCATIONS = (0x06,)                # DIR32: the only relocation the data sections placed here carry


def _is_data(section):
    return section['size'] and section['data'] and section['flags'] & 0x40 and not section['flags'] & 0x20 and \
        not section['name'].startswith(('.debug', '.drectve'))


def data_rows(executable, archives, rows, references):
    """Initialised data sections (.data, .rdata, .xdata$x, .CRT$X..) of the library members, linked in place
    (lane O288): the counterpart of the code rows for the members' data. A section is placed when
      - its member is one the ledger already links code from (same archive and position), or the member has no
        code at all (a data-only member: ctype, constpow, days, ...; the earlier archive wins on a duplicate name),
        or, for UUID.LIB, the member defines an id an accepted row references;
      - its address follows from evidence, all of it agreeing: a relocation of a placed code row (the target less
        the inline addend less the symbol's offset in the section), or an accepted row's reference to a symbol the
        section defines;
      - the section's bytes, each relocation site holding the value the image holds, equal the image, and every
        relocation whose symbol the evidence places holds that symbol's address plus the inline addend;
      - it lies in file-backed data, overlaps no other placed section, and is not a COMDAT an accepted row
        references (the linker kept the game's copy of a folded literal or constant).
    Returns (rows, skipped)."""
    from coff import Coff
    import pefile
    pe = pefile.PE(str(executable), fast_load=True)
    base = pe.OPTIONAL_HEADER.ImageBase
    raw = [(base + s.VirtualAddress, s.get_data()[:min(s.SizeOfRawData, s.Misc_VirtualSize)]) for s in pe.sections
           if not s.Characteristics & 0x20 and s.Name.rstrip(b'\0') in (b'.rdata', b'.data')]

    def original(va, n):
        for start, data in raw:
            if start <= va and va + n <= start + len(data):
                return data[va - start:va - start + n]
        return None
    objects = {}

    def member(path, position):
        key = (path, position)
        if key not in objects:
            if path not in objects:
                objects[path] = list(LI.archive_members(path))
            name, obj = objects[path][position]
            try:
                objects[key] = (name.split('\\')[-1], Coff(obj))
            except ValueError:
                objects[key] = (name.split('\\')[-1], None)
        return objects[key]
    by_sha = {sha(path.read_bytes()): (name, role, path) for name, role, path, _ in archives}
    # Evidence: where the placed code rows' relocations put each symbol.
    external = {}                                  # name -> {address}
    local = {}                                     # (archive sha, position, section number) -> {(base, row entry)}
    coded = set()
    for row in rows:
        if row['archive_sha256'] not in by_sha or row.get('section_index', -1) < 0:
            continue
        path = by_sha[row['archive_sha256']][2]
        coded.add((row['archive_sha256'], row['member_index']))
        _, coff = member(path, row['member_index'])
        code = [s for s in coff.sections if s['flags'] & 0x20 and s['size'] and s['data']]
        section = code[row['section_index']]
        entry = int(row['entry'], 16)
        resolved = {r['offset']: r['resolved'] for r in row['relocations']}
        for offset, index, kind in section['relocs']:
            symbol = coff.symbols[index]
            addend = struct.unpack_from('<I', section['data'], offset)[0]
            if offset not in resolved or kind not in (0x06, 0x14):
                continue
            value = resolved[offset]
            target = (value - addend if kind == 0x06 else entry + offset + 4 + value - addend) & 0xFFFFFFFF
            if symbol['section'] > 0:
                local.setdefault((row['archive_sha256'], row['member_index'], symbol['section']), set()).add(
                    ((target - symbol['value']) & 0xFFFFFFFF, '%s by %s at %s' % (symbol['name'], row['member'], row['entry'])))
            else:
                external.setdefault(symbol['name'], set()).add(target)
    from_rows = {name: set(addresses) for name, addresses in references.items()}
    out, skipped, taken, names_seen = [], [], [], set()
    for name, role, path, _ in archives + [UUID_ARCHIVE + (None,)]:
        digest = sha(path.read_bytes())
        if path not in objects:
            objects[path] = list(LI.archive_members(path))
        for position in range(len(objects[path])):
            member_name, coff = member(path, position)
            if coff is None:
                continue
            has_code = any(s['flags'] & 0x20 and s['size'] for s in coff.sections)
            defined = {s['name'] for s in coff.symbols.values() if s['storage'] == 2 and s['section'] > 0}
            if (digest, position) in coded:
                why = 'member linked by the ledger'
            elif name == 'UUID.LIB':
                if not defined & set(from_rows):
                    continue
                why = 'interface id an accepted row references'
            elif not has_code and member_name not in names_seen:
                why = 'data-only member'
            else:
                continue
            for number, section in enumerate(coff.sections, 1):
                if not _is_data(section):
                    continue
                evidence = set(local.get((digest, position, number), ()))
                for symbol in coff.symbols.values():
                    if symbol['section'] == number and symbol['storage'] == 2:
                        for address in external.get(symbol['name'], set()) | from_rows.get(symbol['name'], set()):
                            evidence.add(((address - symbol['value']) & 0xFFFFFFFF, symbol['name']))
                if not evidence:
                    continue
                bases = {b for b, _ in evidence}
                item = dict(member=member_name, section=section['name'], bytes=section['size'], archive=name,
                            archive_role=role)
                if len(bases) != 1:
                    skipped.append(dict(item, reason='evidence places the section at %s' % ', '.join('%08x' % b for b in sorted(bases))))
                    continue
                address = bases.pop()
                image = original(address, section['size'])
                if image is None:
                    skipped.append(dict(item, address='%08x' % address, reason='outside file-backed data'))
                    continue
                if section['flags'] & 0x1000 and any(address <= a < address + section['size']
                                                     for addresses in from_rows.values() for a in addresses):
                    skipped.append(dict(item, address='%08x' % address, reason='COMDAT an accepted row references: the game\'s copy'))
                    continue
                patched = bytearray(section['data'])
                relocations, problem = [], None
                for offset, index, kind in section['relocs']:
                    symbol = coff.symbols[index]
                    if kind not in DATA_RELOCATIONS:
                        problem = 'relocation type %d' % kind; break
                    value = struct.unpack_from('<I', image, offset)[0]
                    addend = struct.unpack_from('<I', section['data'], offset)[0]
                    struct.pack_into('<I', patched, offset, value)
                    relocations.append(dict(offset=offset, type=kind, resolved=value))
                    known = external.get(symbol['name'], set()) | from_rows.get(symbol['name'], set()) \
                        if symbol['storage'] == 2 else {b + symbol['value'] for b, _ in local.get((digest, position, symbol['section']), ())}
                    if known and (value - addend) & 0xFFFFFFFF not in known:
                        problem = '%s holds %08x, the evidence places it elsewhere' % (symbol['name'], value); break
                if problem or bytes(patched) != image:
                    skipped.append(dict(item, address='%08x' % address, reason=problem or 'bytes differ from the original'))
                    continue
                if any(a < address + section['size'] and address < b for a, b in taken):
                    skipped.append(dict(item, address='%08x' % address, reason='overlaps a placed section'))
                    continue
                taken.append((address, address + section['size']))
                symbols = sorted(s['name'] for s in coff.symbols.values() if s['section'] == number and
                                 (s['storage'] == 2 or s['storage'] == 3 and not s['name'].startswith('.')))
                out.append(dict(address='%08x' % address, bytes=section['size'], archive=name, archive_role=role,
                                archive_sha256=digest, member=member_name, member_index=position, section_number=number,
                                section=section['name'], admitted=why,
                                evidence=sorted(e for _, e in evidence)[:3], symbols=symbols[:8],
                                relocations=relocations, sha256=sha(image)))
            if not has_code:
                names_seen.add(member_name)
    out.sort(key=lambda r: int(r['address'], 16))
    return out, skipped


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--config', type=Path, default=REPOSITORY / 'private/original-target.local.json')
    ap.add_argument('--region', nargs=2, type=lambda x: int(x, 0), metavar=('LO', 'HI'), default=(0x781000, 0x79A000))
    ap.add_argument('--write', action='store_true', help='write %s' % MANIFEST.relative_to(REPOSITORY))
    args = ap.parse_args()
    executable = Path(json.loads(args.config.read_text())['executable'])
    base, text = LI.load_text(executable)
    lo, hi = args.region
    archives = [(name, role, path, archive_sections(path)) for name, role, path in DEFAULT_ARCHIVES if path.exists()]
    accepted = accepted_extents()
    rows, skipped = [], []
    from inventory import Inventory
    boundaries = {a for a, _b, _s in accepted} | set(Inventory().all_functions())
    for va, s in place(text, base, lo, hi, archives, boundaries):
        n = len(s['raw']); off = va - base
        original = text[off:off + n]
        overlap = next(((a, b, sym) for a, b, sym in accepted if a < va + n and va < b), None)
        if overlap:
            skipped.append(dict(entry='%08x' % va, bytes=n, member=s['member'], symbols=s['symbols'][:2],
                                accepted_entry='%08x' % overlap[0], accepted_symbol=overlap[2][:50]))
            continue
        patched = bytearray(s['raw'])
        relocations = []
        ok = True
        for roff, rtype, _name in s['relocs']:
            width = REL_WIDTH.get(rtype)
            if width is None or roff + width > n:
                ok = False; break
            value = struct.unpack_from('<I', original, roff)[0]
            struct.pack_into('<I', patched, roff, value)
            relocations.append(dict(offset=roff, type=rtype, resolved=value))
        if not ok or bytes(patched) != original:
            skipped.append(dict(entry='%08x' % va, bytes=n, member=s['member'], symbols=s['symbols'][:2],
                                reason='relocation type unsupported' if not ok else 'patched member differs from original'))
            continue
        rows.append(dict(entry='%08x' % va, bytes=n, archive=s['archive'], archive_role=s['role'],
                         archive_sha256=s['archive_sha256'], member=s['member'], member_index=s['member_index'],
                         section_index=s['section_index'], **({'assignment': s['assignment']} if s.get('assignment') else {}),
                         section=s['section'], symbols=s['symbols'][:8], relocations=relocations, sha256=sha(original)))
    identified = json.loads(MANIFEST.read_text()).get('identified', []) if MANIFEST.exists() else []
    extra = identified_rows(text, base, executable, archives, rows, identified)
    replaced = {r['entry'] for r in extra}
    for r in extra:
        e = int(r['entry'], 16)
        overlap = [x for x in rows if x['entry'] not in replaced and int(x['entry'], 16) < e + r['bytes'] and e < int(x['entry'], 16) + x['bytes']]
        if overlap or any(a < e + r['bytes'] and e < b for a, b, _ in accepted):
            raise SystemExit('identified %s overlaps a searched row or an accepted source region' % r['entry'])
    rows = [r for r in rows if r['entry'] not in replaced] + extra
    covered = bytearray(len(text))
    for r in rows:
        e = int(r['entry'], 16) - base; covered[e:e + r['bytes']] = b'\1' * r['bytes']
    thunk_rows, thunk_skips, import_libs = import_thunks(text, base, executable, covered, accepted)
    rows += thunk_rows; skipped += thunk_skips
    rows.sort(key=lambda r: int(r['entry'], 16))
    archive_meta = [(name, role, sha(path.read_bytes())) for name, role, path, _ in archives]
    archive_meta += [(name, 'VC6 RTM import library', digest) for name, (path, digest) in sorted(import_libs.items())]
    archives_out = [dict(name=name, role=role, sha256=digest, members_used=sum(1 for r in rows if r['archive_sha256'] == digest))
                    for name, role, digest in archive_meta]
    import catalog_io
    references = {}
    for table in catalog_io.load(CATALOG, references=False)['population_references'].values():
        for symbol, address in table.items():
            if isinstance(address, int):
                references.setdefault(symbol, set()).add(address)
    data, data_skipped = data_rows(executable, archives, rows, references)
    for row in data:
        if not any(a['sha256'] == row['archive_sha256'] for a in archives_out):
            archives_out.append(dict(name=row['archive'], role=row['archive_role'], sha256=row['archive_sha256'], members_used=0))
    for a in archives_out:
        a['data_sections_used'] = sum(1 for r in data if r['archive_sha256'] == a['sha256'])
    archives_out = [a for a in archives_out if a['members_used'] or a['data_sections_used']]   # archives the build opens
    doc = dict(schema='original-target-library-v1',
               scope='Identified library code linked from pinned archives in place of original-byte scaffold; own ledger category, not source credit. '
                     'Generated by tools/original_target/library_link.py; identity by relocation-masked byte search (library_identity.py).',
               region=['%08x' % lo, '%08x' % hi], archives=archives_out, identified=identified, regions=rows,
               skipped_overlapping_accepted=[s for s in skipped if 'accepted_entry' in s],
               skipped_other=[s for s in skipped if 'accepted_entry' not in s],
               # Lane O288: the linked members' initialised data sections, placed in the image's data (data_rows).
               data_regions=data, data_skipped=data_skipped)
    total = sum(r['bytes'] for r in rows)
    print('library regions: %d (%s B, of which %d import thunks %s B); skipped overlapping accepted source: %d (%s B); other skips: %d' % (
        len(rows), format(total, ','), len(thunk_rows), format(6 * len(thunk_rows), ','), len(doc['skipped_overlapping_accepted']),
        format(sum(s['bytes'] for s in doc['skipped_overlapping_accepted']), ','), len(doc['skipped_other'])))
    print('library data sections: %d (%s B); refused: %d' % (len(data), format(sum(r['bytes'] for r in data), ','),
                                                           len(data_skipped)))
    for sk in doc['skipped_other'][:6]:
        print('  skip', sk)
    for a in archives_out:
        print('  %s (%s): %d members used, sha256 %s' % (a['name'], a['role'], a['members_used'], a['sha256'][:16]))
    if args.write:
        MANIFEST.write_text(json.dumps(doc, indent=1) + '\n')
        toolchain = REPOSITORY / 'manifests/toolchain.json'      # pins only grow: the frozen ledger's stay
        pins = json.loads(toolchain.read_text())
        pins.setdefault('libraries', {})
        for a in archives_out:
            if a['members_used'] or a.get('data_sections_used'):
                pins['libraries']['%s (%s)' % (a['name'], a['role'])] = a['sha256']
        toolchain.write_text(json.dumps(pins, indent=2) + '\n')
        print('wrote', MANIFEST, 'and the library pins in', toolchain.name)


if __name__ == '__main__':
    main()
