#!/usr/bin/env python3
"""Strictly accept hand-written sources, adding new regions or replacing old ones.

Input: a JSON plan listing sources, each with its original entry and the
mangled symbol prefix of the function it defines:

  {"name": "rawfileclass-v1",
   "sources": [{"entry": "006394d0",
                "draft": "build/class-work/RawFileClass/RawFileClass_Is_Open_006394d0.cpp",
                "source": "src/recovered/classes/RawFileClass/RawFileClass_Is_Open_006394d0.cpp",
                "symbol_prefix": "?Is_Open@RawFileClass@@",
                "semantic_name": "RawFileClass_Is_Open_006394d0"}]}

Drafts live outside src/recovered/ (the build refuses uncatalogued sources);
an exact draft is copied to its `source` destination on acceptance. References are bound from manifests/symbols.json
(original names), accepted catalog symbols, address-named symbols, imports
and `// @ref NAME=ADDRESS` comments. The population is frozen against the
frozen inventory bounds (the region's current extent when replacing) and goes
through compile_candidates.py's strict audit. Only exact sources are
installed; a replaced region's old file is removed. If nothing matches, the
catalog is untouched and the new files are left for further iteration.

Run ./build.command afterwards; it must reproduce the complete file.
"""
import argparse
import json
from pathlib import Path
import re
import sys

REPOSITORY = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(Path(__file__).resolve().parent))

from canonical import sha
import diff_candidate as diff
from inventory import PASSES, Inventory
from promote_sweep import CONFIGS, gap_padding, references as seed_references
from regenerate_seeds import sync_headers

SYMBOLS = REPOSITORY / 'manifests/symbols.json'


def named_symbols():
    """Original-name database: mangled prefix -> address."""
    if not SYMBOLS.exists():
        return {}
    rows = json.loads(SYMBOLS.read_text())['symbols']
    return {r['mangled_prefix']: int(r['address'], 16) for r in rows if r.get('mangled_prefix')}


def bind(text, known):
    """Reference map for one source: address-named symbols and @ref comments,
    plus every known name (import slots, original names) the text mentions.
    The strict audit refuses any relocation left unbound or bound ambiguously."""
    refs = seed_references(text, 0, {})
    for name, address in known.items():
        word = re.sub(r'^(__imp__|_)', '', name).split('@')[0].lstrip('?')
        if word and re.search(r'\b%s\b' % re.escape(word), text):
            refs[name] = address
    return refs


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('plan', type=Path)
    parser.add_argument('--output', type=Path, help='new private directory (default private/.../accept-<name>)')
    parser.add_argument('--config', type=Path, default=REPOSITORY / 'private/original-target.local.json')
    args = parser.parse_args()
    from compile_candidates import compile_population
    from verify_manifest import Audit, TARGET_SHA256
    plan = json.loads(args.plan.read_text())
    config = json.loads(args.config.read_bytes())
    audit = Audit(REPOSITORY, config['executable'])
    catalog_path = REPOSITORY / 'manifests/original_target.json'
    catalog = json.loads(catalog_path.read_bytes())
    sync_headers(catalog); catalog_path.write_text(json.dumps(catalog, indent=2) + '\n')
    existing = {r['entry']: r for r in catalog['regions']}
    known = diff.known_references(catalog)
    output = (args.output or REPOSITORY / 'private/original-target-20261020' / ('accept-' + plan['name'])).resolve()
    if output.exists():
        raise SystemExit('output exists: %s' % output)
    inventory = Inventory()
    by_pass, replacing = {}, set()
    for item in plan['sources']:
        entry = int(item['entry'], 16)
        directory, bound = inventory.function(entry)
        if entry in existing:
            replacing.add(entry)
            old = existing[entry]
            # Replacement keeps the accepted extent and its population's pass.
            for candidate_pass in PASSES:
                rows = inventory.rows(candidate_pass)
                if entry in rows and sha((candidate_pass / 'functions.jsonl').read_bytes()) == next(
                        p['inventory_sha256'] for p in catalog['populations'] if p['id'] == old['population']):
                    directory, bound = candidate_pass, rows[entry]
        aligned = directory.with_name(directory.name + '-aligned')
        by_pass.setdefault(aligned if aligned.exists() else directory, []).append((entry, bound, item))
    output.mkdir(parents=True)
    results = []
    next_population = max(int(p['id'].split('-')[1]) for p in catalog['populations']) + 1
    installs = []
    for directory, entries in sorted(by_pass.items()):
        gaps_path = directory / 'unassigned-executable.jsonl'
        gaps = {int(g['start'], 16): g for g in map(json.loads, gaps_path.read_text().splitlines())}
        candidates = []
        for entry, bound, item in entries:
            path = REPOSITORY / item['draft']; text = path.read_text()
            body = audit.original(entry, int(bound['ranges'][0]['end_inclusive'], 16) + 1 - entry)
            if entry in existing:
                pad = audit.original(entry + len(body), existing[entry]['padding_bytes'])
                provenance = gaps.get(entry + len(body)) if pad else None
                pad_hex = pad.hex()
            else:
                pad_hex, provenance = gap_padding(audit.original, gaps, entry + len(body))
            region = body + bytes.fromhex(pad_hex)
            candidates.append(dict(entry=entry, method='%08x' % entry, source=str(path),
                                   source_sha256=sha(path.read_bytes()), symbol_prefix=item['symbol_prefix'],
                                   references=bind(text, known), body_bytes=len(body),
                                   body_sha256=sha(body), region_bytes=len(region), region_sha256=sha(region),
                                   padding_hex=pad_hex, padding_provenance=provenance,
                                   original_inventory_row=bound))
        population = dict(executable_sha256=TARGET_SHA256, inventory=str((directory / 'functions.jsonl').relative_to(REPOSITORY)),
                          inventory_sha256=sha((directory / 'functions.jsonl').read_bytes()),
                          gap_inventory_sha256=sha(gaps_path.read_bytes()), source_model='hand-written-' + plan['name'],
                          candidates=candidates)
        label = directory.name; manifest_path = output / (label + '.json')
        manifest_path.write_text(json.dumps(population, indent=1))
        try:
            receipt = compile_population(manifest_path, output / label, config, replacing=replacing)
        except ValueError as error:
            results.append(dict(pass_=label, error=str(error))); continue
        accepted = json.loads(Path(receipt['accepted_manifest']).read_bytes())
        report = json.loads((output / label / 'report.json').read_bytes())
        missed = sorted({r['method'] for r in report['results'] if 'method' in r} -
                        {'%08x' % a['entry'] for a in accepted['accepted']})
        results.append(dict(pass_=label, candidates=len(candidates), accepted=len(accepted['accepted']), missed=missed))
        if accepted['accepted']:
            installs.append((directory, gaps_path, population, manifest_path, receipt, accepted, entries))
    for directory, gaps_path, population, manifest_path, receipt, accepted, entries in installs:
        population_id = 'population-%02d' % next_population; next_population += 1
        catalog['populations'].append(dict(id=population_id, inventory_sha256=population['inventory_sha256'],
                                           gaps_sha256=population['gap_inventory_sha256'],
                                           historical_population_sha256=sha(manifest_path.read_bytes()),
                                           historical_acceptance_sha256=sha(Path(receipt['accepted_manifest']).read_bytes())))
        items = {e: item for e, _, item in entries}
        keys = ['entry', 'method', 'symbol', 'symbol_prefix', 'options', 'body_bytes', 'body_sha256', 'padding_bytes',
                'full_extent_bytes', 'full_extent_sha256', 'references', 'relocations', 'source_sha256']
        for row in accepted['accepted']:
            item = items[row['entry']]
            region = {k: row.get(k, {}) for k in keys}
            region.update(source=item['source'], population=population_id,
                          padding_sha256=sha(bytes.fromhex(row['padding_hex'])),
                          boundary_confidence='Frozen independent analysis hypothesis; exact compiler extent, not certified function',
                          source_quality_family='hand-written')
            if item.get('semantic_name'):
                region['semantic_name'] = item['semantic_name']
            destination = REPOSITORY / item['source']
            if destination.exists() and destination.read_bytes() != (REPOSITORY / item['draft']).read_bytes() and \
                    not (existing.get(row['entry']) and existing[row['entry']]['source'] == item['source']):
                raise SystemExit('refusing to overwrite %s' % destination)
            destination.parent.mkdir(parents=True, exist_ok=True)
            destination.write_bytes((REPOSITORY / item['draft']).read_bytes())
            old = existing.get(row['entry'])
            if old:
                region['source_order'] = old['source_order']
                if old['source'] != item['source']:
                    (REPOSITORY / old['source']).unlink()
                catalog['regions'][catalog['regions'].index(old)] = region
            else:
                region['source_order'] = max(r['source_order'] for r in catalog['regions']) + 1
                catalog['regions'].append(region)
        for name in CONFIGS:
            path = REPOSITORY / 'private' / name
            if path.exists():
                document = json.loads(path.read_bytes())
                document['populations'][population_id] = dict(inventory=population['inventory'],
                                                               gaps=str(gaps_path.relative_to(REPOSITORY)))
                path.write_text(json.dumps(document, indent=2) + '\n')
    catalog_path.write_text(json.dumps(catalog, indent=2) + '\n')
    (output / 'results.json').write_text(json.dumps(results, indent=1))
    print(json.dumps(results, indent=1))


if __name__ == '__main__':
    main()
