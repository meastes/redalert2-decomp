#!/usr/bin/env python3
"""Render reviewed readable C++ to NEW ignored candidates, never canonical src.

Only standard-library code is imported. Plan/template are byte-free tracked
proposals; private original/evidence paths are supplied explicitly at invocation.
No compiler, original-code execution or historical ignored Python is invoked.
"""
import argparse
import hashlib
import json
from pathlib import Path
from source_paths import source_path

APPROVED_STATUS = 'independent-original-freeze-approved-for-bounded-source-modeling'


def digest(data):
    return hashlib.sha256(data).hexdigest()


def require(condition, message):
    if not condition:
        raise ValueError(message)


def render_family(repository, plan_path, template_path, executable, evidence_paths, output):
    repository = Path(repository).resolve()
    output = Path(output).resolve()
    require(output.is_relative_to(repository / 'private') or output.is_relative_to(repository / 'build'),
            'Candidate output must be under ignored private/build, never canonical source')
    require(not output.exists(), 'Candidate output must be new; overwrites are forbidden')
    plan = json.loads(Path(plan_path).read_bytes())
    require(plan['schema'] == 'ra2-readable-word-storage-plan-v1', 'Wrong family plan schema')
    template_bytes = Path(template_path).read_bytes()
    require(digest(template_bytes) == plan['template_sha256'], 'Template hash drift')
    template = template_bytes.decode('utf-8')
    original = Path(executable).read_bytes()
    require(len(original) == plan['target']['size'] and digest(original) == plan['target']['sha256'],
            'Wrong original target')
    require(set(evidence_paths) == set(plan['evidence_sha256']), 'Missing/extra private evidence binding')
    evidence = {}
    for name, expected in plan['evidence_sha256'].items():
        data = Path(evidence_paths[name]).read_bytes()
        require(digest(data) == expected, 'Original evidence hash drift: ' + name)
        evidence[name] = data
    facts = [json.loads(line) for line in evidence['facts'].splitlines() if line.strip()]
    ready = {row['entry']: row for row in facts if not row['refusals']}
    held = sorted(row['entry'] for row in facts if row['refusals'])
    review = json.loads(evidence['peer_review'])
    require(review['status'] == APPROVED_STATUS, 'Original freeze was not independently approved')
    require(review['ready_regions'] == len(ready) == len(plan['regions']) and len(ready) > 0,
            'Original ready count differs')
    require(review['body_bytes'] == sum(row['body_bytes'] for row in plan['regions']) and
            review['padding_bytes'] == sum(row['padding_bytes'] for row in plan['regions']),
            'Original review byte accounting differs')
    require(held == sorted(plan['held_entries']) and held == [int(review['held_entry'], 16)],
            'Held entries differ; do not generate refused source')
    require(set(ready) == {row['entry'] for row in plan['regions']}, 'Planned source entries differ')
    require(len({row['entry'] for row in plan['regions']}) == len(plan['regions']), 'Duplicate source entries')
    catalog = json.loads((repository / 'manifests/original_target.json').read_bytes())
    require(catalog['target'] == plan['target'], 'Wrong canonical target')
    current = {row['entry']: row for row in catalog['regions']}
    sources = []
    for row in plan['regions']:
        entry = row['entry']
        canonical = current[entry]
        source_path(repository, canonical['source'])
        fact = ready[entry]
        require(row['body_bytes'] == fact['body_bytes'] == 93 and row['padding_bytes'] == fact['padding_bytes'] == 3,
                'Unsupported family extent')
        require(row['body_sha256'] == fact['body_sha256'] and
                row['full_extent_sha256'] == fact['full_region_sha256'], 'Original region hash differs')
        key = '%08x' % entry
        expected_references = {'_allocate_storage_' + key: fact['allocation_target'],
                               '_base_dispatch_' + key: fact['base_table'],
                               '_derived_dispatch_' + key: fact['derived_table']}
        require(row['references'] == expected_references, 'Original field/call bindings differ')
        source = template.replace('@ENTRY@', key).replace('@TARGET_SHA256@', plan['target']['sha256']).encode('utf-8')
        require(digest(source) == row['source_sha256'], 'Rendered source differs from frozen readable family')
        sources.append((dict(row, canonical_source=canonical['source']), source))
    # Every original/model check precedes output creation. Canonical files are
    # neither consulted as templates nor opened for writing.
    output.mkdir(parents=True, exist_ok=False)
    candidates = []
    for row, source in sources:
        path = output / row['canonical_source']
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(source)
        candidates.append(dict(row, source=str(path), source_sha256=digest(source)))
    manifest = dict(schema='ra2-readable-candidate-family-v1', target=plan['target'],
                    plan_sha256=digest(Path(plan_path).read_bytes()), template_sha256=digest(template_bytes),
                    evidence_sha256=plan['evidence_sha256'], candidates=candidates,
                    generation_policy='New ignored candidate outputs only; canonical manual edits are never overwritten')
    (output / 'candidate-manifest.json').write_text(json.dumps(manifest, indent=2) + '\n')
    return manifest


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--repository', type=Path, required=True)
    parser.add_argument('--plan', type=Path, required=True)
    parser.add_argument('--template', type=Path, required=True)
    parser.add_argument('--exe', type=Path, required=True)
    parser.add_argument('--evidence-inputs', type=Path, required=True,
                        help='Private JSON map from evidence IDs to immutable original evidence paths')
    parser.add_argument('--output', type=Path, required=True)
    args = parser.parse_args()
    result = render_family(args.repository, args.plan, args.template, args.exe,
                           json.loads(args.evidence_inputs.read_bytes()), args.output)
    print(json.dumps(dict(candidates=len(result['candidates']), output=str(args.output))))


if __name__ == '__main__':
    main()
