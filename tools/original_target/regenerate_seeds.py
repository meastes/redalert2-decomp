#!/usr/bin/env python3
"""Regenerate accepted seed-generated sources with the current seed generator.

Only canonical sources from the ghidra-seed-sweep family that still carry the
seed-generated marker (or the pre-marker seed banner) are rewritten; a file
edited by hand has the marker removed and is never touched. Catalog source
hashes are updated and the shared header list is synchronized with
src/shared. Run ./build.command afterwards: its strict extent checks prove the
regenerated sources still compile to the original bytes.
"""
import argparse
import json
from pathlib import Path
import sys

REPOSITORY = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(Path(__file__).resolve().parent))

from canonical import sha
from inventory import Inventory
from seed_candidate import MARKER, accepted_sources, seed

OLD_BANNER = '// Ghidra seed for 0x'


def regenerable(text):
    return MARKER.splitlines()[0] in text or text.startswith(OLD_BANNER)


def sync_headers(catalog):
    known = {h['path']: h for h in catalog.get('headers', [])}
    for path in sorted((REPOSITORY / 'src/shared').rglob('*.hpp')):
        relative = path.relative_to(REPOSITORY).as_posix()
        known[relative] = dict(path=relative, sha256=sha(path.read_bytes()))
    catalog['headers'] = [known[k] for k in [h['path'] for h in catalog.get('headers', [])] if k in known] + \
                         [v for k, v in known.items() if k not in {h['path'] for h in catalog.get('headers', [])}]


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--dry-run', action='store_true')
    args = parser.parse_args()
    catalog_path = REPOSITORY / 'manifests/original_target.json'
    catalog = json.loads(catalog_path.read_bytes())
    accepted = accepted_sources(catalog)
    # Regenerate each seed from the inventory pass its population was accepted
    # under (matched by functions.jsonl hash), so bounds and exports never drift.
    from inventory import PASSES
    by_hash = {}
    for directory in PASSES:
        by_hash[sha((directory / 'functions.jsonl').read_bytes())] = directory
    population_pass = {p['id']: by_hash.get(p['inventory_sha256']) for p in catalog['populations']}
    inventories = {}
    changed = kept = 0
    for region in catalog['regions']:
        if region.get('source_quality_family') != 'ghidra-seed-sweep':
            continue
        path = REPOSITORY / region['source']
        current = path.read_text()
        if not regenerable(current):
            kept += 1; continue
        directory = population_pass.get(region['population'])
        if directory is None:
            kept += 1; continue
        inventory = inventories.setdefault(directory, Inventory([directory] + [d for d in PASSES if d != directory]))
        text = seed(region['entry'], inventory, accepted)
        if text == current:
            continue
        changed += 1
        if not args.dry_run:
            path.write_text(text); region['source_sha256'] = sha(path.read_bytes())
    if not args.dry_run:
        sync_headers(catalog)
        catalog_path.write_text(json.dumps(catalog, indent=2) + '\n')
    print(json.dumps(dict(regenerated=changed, kept_manual=kept, dry_run=args.dry_run)))


if __name__ == '__main__':
    main()
