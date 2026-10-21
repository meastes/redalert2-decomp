#!/usr/bin/env python3
"""Find vtables in the original image and rank classes by unrecovered bytes.

A vtable hypothesis is a run of dwords in a data section whose values are
inventory function entries, starting at an address that some instruction
stores into memory (`mov dword ptr [reg+disp], imm32`, the constructor and
destructor vptr write). Runs are split where another stored address begins.

For each vtable the report lists its slot functions, the functions that store
it (constructor/destructor candidates), accepted vs remaining body bytes, and
the vtable sharing the most slots (a likely base or sibling). Working a class
means recovering its layout once from those stores and sweeping all its slots
and constructors with shared types.

Hypotheses only: a run may merge adjacent tables, include non-virtual data, or
miss slots that point at unanalysed code.
"""
import argparse
from bisect import bisect_right
from collections import Counter
import json
from pathlib import Path
import struct
import sys

REPOSITORY = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(Path(__file__).resolve().parent))


def function_spans(functions):
    spans = []
    for entry, row in functions.items():
        for span in row['ranges']:
            spans.append((int(span['start'], 16), int(span['end_inclusive'], 16) + 1, entry))
    spans.sort()
    return spans


def containing(spans, starts, address):
    index = bisect_right(starts, address) - 1
    if index >= 0 and spans[index][0] <= address < spans[index][1]:
        return spans[index][2]
    return None


def pointer_runs(data, base, entries, minimum=2):
    """Yield (address, [targets]) for aligned runs of function-entry dwords."""
    run_start, run = None, []
    for offset in range(0, len(data) - 3, 4):
        value = struct.unpack_from('<I', data, offset)[0]
        if value in entries:
            if run_start is None:
                run_start = base + offset
            run.append(value)
            continue
        if len(run) >= minimum:
            yield run_start, run
        run_start, run = None, []
    if len(run) >= minimum:
        yield run_start, run


def store_sites(decoder, text, text_base, value):
    """Addresses of `mov dword ptr [mem], value` instructions in text."""
    needle = struct.pack('<I', value); sites = []
    position = text.find(needle)
    while position >= 0:
        for back in range(2, 8):
            start = position - back
            if start < 0:
                break
            insn = next(decoder.disasm(text[start:position + 4], text_base + start, 1), None)
            if (insn and insn.size == back + 4 and insn.mnemonic == 'mov' and
                    insn.op_str.startswith('dword ptr [') and insn.op_str.endswith(hex(value))):
                sites.append(text_base + start); break
        position = text.find(needle, position + 1)
    return sites


def split_runs(runs, stored):
    """Split each pointer run at every stored (vptr) address inside it."""
    for start, targets in runs:
        cuts = [i for i in range(len(targets)) if start + 4 * i in stored]
        if not cuts:
            continue
        for a, b in zip(cuts, cuts[1:] + [len(targets)]):
            yield start + 4 * a, targets[a:b]


def analyse(pe, functions, accepted, decoder):
    base = pe.OPTIONAL_HEADER.ImageBase
    sections = {s.Name.rstrip(b'\0').decode(errors='replace'): s for s in pe.sections}
    text_section = next(s for s in pe.sections if s.Characteristics & 0x20)
    text = text_section.get_data()[:text_section.Misc_VirtualSize]
    text_base = base + text_section.VirtualAddress
    entries = set(functions)
    runs = []
    for name, section in sections.items():
        if section is text_section or not section.Characteristics & 0x40:
            continue
        runs += list(pointer_runs(section.get_data()[:section.Misc_VirtualSize],
                                  base + section.VirtualAddress, entries))
    spans = function_spans(functions); starts = [s[0] for s in spans]
    stored = {}
    for start, targets in runs:
        for index in range(len(targets)):
            address = start + 4 * index
            sites = store_sites(decoder, text, text_base, address)
            if sites:
                stored[address] = sites
    lengths = {e: sum(int(s['end_inclusive'], 16) + 1 - int(s['start'], 16) for s in r['ranges'])
               for e, r in functions.items()}
    tables = []
    for address, targets in split_runs(runs, stored):
        unique = list(dict.fromkeys(targets))
        writers = sorted({containing(spans, starts, site) for site in stored[address]} - {None})
        members = list(dict.fromkeys(unique + writers))
        done = [e for e in members if e in accepted]
        tables.append(dict(vtable='%08x' % address, slots=len(targets), unique_slots=len(unique),
                           slot_entries=['%08x' % e for e in targets],
                           vptr_writers=['%08x' % e for e in writers],
                           accepted_functions=len(done), member_functions=len(members),
                           accepted_bytes=sum(accepted[e] for e in done),
                           remaining_bytes=sum(lengths[e] for e in members if e not in accepted)))
    slot_owner = {}
    for table in tables:
        for slot in set(table['slot_entries']):
            slot_owner.setdefault(slot, []).append(table['vtable'])
    for table in tables:
        shared = Counter(other for slot in set(table['slot_entries']) for other in slot_owner[slot]
                         if other != table['vtable'])
        table['most_shared'] = (dict(vtable=shared.most_common(1)[0][0], slots=shared.most_common(1)[0][1])
                                if shared else None)
    tables.sort(key=lambda t: -t['remaining_bytes'])
    return tables


def write_markdown(path, tables):
    lines = ['# Vtable class inventory (hypotheses)', '',
             '%d vtables; %d slot/writer functions accepted; %d body bytes remaining in members.' % (
                 len(tables), sum(t['accepted_functions'] for t in tables),
                 sum(t['remaining_bytes'] for t in tables)), '',
             '| vtable | slots | writers | accepted | remaining bytes | most shared |',
             '| --- | ---: | --- | ---: | ---: | --- |']
    for t in tables:
        shared = '%s (%d)' % (t['most_shared']['vtable'], t['most_shared']['slots']) if t['most_shared'] else ''
        lines.append('| %s | %d | %s | %d/%d | %d | %s |' % (
            t['vtable'], t['slots'], ' '.join(t['vptr_writers'][:4]) + (' ...' if len(t['vptr_writers']) > 4 else ''),
            t['accepted_functions'], t['member_functions'], t['remaining_bytes'], shared))
    path.write_text('\n'.join(lines) + '\n')


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--output', type=Path, default=REPOSITORY / 'build/classes')
    parser.add_argument('--config', type=Path, default=REPOSITORY / 'private/original-target.local.json')
    args = parser.parse_args()
    import capstone
    import pefile
    from inventory import Inventory
    from verify_manifest import Audit
    config = json.loads(args.config.read_bytes())
    audit = Audit(REPOSITORY, config['executable'])
    catalog = json.loads((REPOSITORY / 'manifests/original_target.json').read_bytes())
    accepted = {r['entry']: r['body_bytes'] for r in catalog['regions']}
    decoder = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    tables = analyse(audit.pe, Inventory().all_functions(), accepted, decoder)
    args.output.mkdir(parents=True, exist_ok=True)
    (args.output / 'vtables.json').write_text(json.dumps(tables, indent=1))
    write_markdown(args.output / 'classes.md', tables)
    print('%d vtables -> %s' % (len(tables), args.output / 'classes.md'))


if __name__ == '__main__':
    main()
