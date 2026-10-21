#!/usr/bin/env python3
"""Search small type variations of near-miss seeds for exact compiler output.

For each entry, start from its Ghidra seed and try single mutations that VC6's
code generation is sensitive to but that do not change which variables or
operations exist:

  * signedness of one declared local or parameter (int <-> uint,
    short <-> ushort, char <-> uchar; undefined4 behaves as uint),
  * the recorded option variants.

Each round compiles every mutation of the current best source in one Wine
session and keeps the best-scoring one (hill climbing). A byte-exact result
fixes the types to the ones consistent with the original machine code; it
still goes through promote_sweep.py's strict acceptance.

Results land in OUTPUT/results.jsonl in the sweep format plus a `source`
field, so `promote_sweep.py --sweep OUTPUT` promotes them unchanged.
"""
import argparse
import json
from pathlib import Path
import re
import sys
import time

REPOSITORY = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(Path(__file__).resolve().parent))

import diff_candidate as diff
from inventory import Inventory
from seed_candidate import MARKER, accepted_sources, seed
from sweep_seeds import score_object

FLIPS = {'int': 'uint', 'uint': 'int', 'undefined4': 'int', 'short': 'ushort', 'ushort': 'short',
         'undefined2': 'short', 'char': 'uchar', 'uchar': 'char', 'byte': 'char', 'undefined1': 'char'}
DECLARATION = re.compile(r'^(\s+)(int|uint|undefined4|short|ushort|undefined2|char|uchar|byte|undefined1)'
                         r'(\s+\**\s*)(\w+);$', re.M)
NOTE = ('// Types adjusted from the Ghidra seed by permute_seeds.py (signedness) to\n'
        '// match the original; edit freely, this file is no longer regenerated.')


def mutations(text):
    """Yield (description, text) single-declaration signedness flips."""
    for match in DECLARATION.finditer(text):
        indent, kind, space, name = match.groups()
        flipped = FLIPS[kind]
        yield ('%s %s->%s' % (name, kind, flipped),
               text[:match.start()] + indent + flipped + space + name + ';' + text[match.end():])
    # Parameters: flip a type in the definition signature and its declaration.
    header = re.search(r'^(\w[^\n]*?)\b(FUN_[0-9a-f]{8})\(([^)\n]*)\)\s*\n\{', text, re.M)
    if header:
        for param in [p.strip() for p in header.group(3).split(',') if p.strip()]:
            parts = param.split()
            if len(parts) == 2 and parts[0] in FLIPS and not parts[1].startswith('*'):
                flipped = FLIPS[parts[0]] + ' ' + parts[1]
                yield ('%s %s->%s' % (parts[1], parts[0], FLIPS[parts[0]]),
                       re.sub(r'\b' + re.escape(param) + r'\b', flipped, text))


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--entries', nargs='+', required=True)
    parser.add_argument('--output', type=Path, required=True)
    parser.add_argument('--rounds', type=int, default=2)
    parser.add_argument('--options', default='0,1,2')
    parser.add_argument('--config', type=Path, default=REPOSITORY / 'private/original-target.local.json')
    args = parser.parse_args()
    import capstone
    from verify_manifest import Audit
    config = json.loads(args.config.read_bytes())
    audit = Audit(REPOSITORY, config['executable'])
    decoder = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    catalog = json.loads((REPOSITORY / 'manifests/original_target.json').read_bytes())
    references = diff.canonical_references(catalog)
    inventory = Inventory(); accepted = accepted_sources(catalog)
    output = args.output.resolve(); output.mkdir(parents=True, exist_ok=True)
    done = set()
    if (output / 'results.jsonl').exists():
        done = {json.loads(l)['entry'] for l in (output / 'results.jsonl').read_text().splitlines()}
    variants = [diff.OPTIONS[int(i)] for i in args.options.split(',')]
    state = {}
    for item in args.entries:
        entry = int(item, 16)
        if '%08x' % entry in done or entry in accepted:
            continue
        try:
            state[entry] = dict(text=seed(entry, inventory, accepted), length=inventory.body_length(entry),
                                best=None, history=[])
        except ValueError:
            continue
    started = time.monotonic()
    from build import wine_command, win
    compiler = win(Path(config['compiler_directory']) / 'CL.EXE')
    for round_index in range(args.rounds + 1):
        trials = []   # (entry, name, description, text, options)
        for entry, s in state.items():
            if s['best'] and s['best']['byte_exact']:
                continue
            if round_index == 0:
                options = [('seed', s['text'])]; option_sets = variants
            else:
                if not s['best']:
                    continue
                options = list(mutations(s['best']['text']))
                option_sets = [s['best']['options'].split()]
            for k, (description, text) in enumerate(options):
                for v, option in enumerate(option_sets):
                    trials.append((entry, '%08x_%d_%d' % (entry, k, v), description, text, option))
        if not trials:
            break
        directory = output / ('round%d' % round_index); directory.mkdir(parents=True, exist_ok=True)
        for first in range(0, len(trials), 150):
            lines = []
            for entry, name, description, text, option in trials[first:first + 150]:
                (directory / (name + '.cpp')).write_text(text)
                obj = directory / (name + '.obj')
                if obj.exists(): obj.unlink()
                lines.append('"%s" %s >"%s" 2>&1' % (compiler, ' '.join('"' + x + '"' for x in diff.BASE_ARGS + option + [
                    '/I' + win(REPOSITORY / 'src'), '/Fo' + win(obj), win(directory / (name + '.cpp'))]),
                    win(directory / (name + '.log'))))
            wine_command(config, directory, lines + ['exit /b 0'], 'permute-%d' % first, timeout=1800)
        for entry, name, description, text, option in trials:
            obj = directory / (name + '.obj'); s = state[entry]
            if not obj.exists():
                continue
            try:
                scored = score_object(audit, decoder, references, obj, entry, s['length'], text)
            except ValueError:
                continue
            candidate = dict(scored, text=text, options=' '.join(option), mutation=description, object=str(obj))
            best = s['best']
            if best is None or (candidate['byte_exact'], candidate['score']) > (best['byte_exact'], best['score']):
                s['best'] = candidate
        for s in state.values():
            if s['best']:
                s['history'].append((s['best']['mutation'], s['best']['score']))
        print('round %d: %d trials, %d exact, %.0fs' % (round_index, len(trials),
              sum(1 for s in state.values() if s['best'] and s['best']['byte_exact']), time.monotonic() - started),
              flush=True)
    sources = output / 'sources'; sources.mkdir(exist_ok=True)
    with (output / 'results.jsonl').open('a') as log:
        for entry, s in state.items():
            best = s['best']
            row = dict(entry='%08x' % entry, length=s['length'])
            if best:
                text = best['text']
                if best['mutation'] != 'seed':
                    text = text.replace(MARKER, NOTE)
                path = sources / ('%08x.cpp' % entry); path.write_text(text)
                row.update({k: v for k, v in best.items() if k not in ('text',)}, source=str(path),
                           history=s['history'])
            else:
                row['status'] = 'compile-failed'
            log.write(json.dumps(row) + '\n')
    print(output / 'results.jsonl')


if __name__ == '__main__':
    main()
