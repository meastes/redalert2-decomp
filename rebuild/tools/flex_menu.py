"""flex_menu.py [--write]: the end-of-week flex menu (owner, 2026-11-21): one row per parked function of the
rebuild with the flex that would land it. Rows only: no flex lands without the user's word.

Sources: rebuild/manifest/tail_buckets.csv (run `tailmap.py --write` first: every row of units.json that is not
exact, with its bucket), units.json `count_sensitive`, every RA2_NON_MATCHING guard in rebuild/src (its label
gives the score; guarded drafts with no row of their own are listed too), variation_candidates.csv,
no_draft_queue.csv and function_map.csv of main (sizes of rows the rebuild has not bounded).

Flex, first that applies (the others that also apply go to `also`):
  a  hand-made variation already known: on variation_candidates.csv, or the guard says the text is exact
     but some of its forms have no reference text (a lane's find)
  b  exact when checked on its own: tailmap bucket exact_when_open (exact with every guard of the unit open)
  c  kept unused declarations would hold it: a count-sensitive park (exact under a declaration count window)
  d  another named allowance (named in `flex_note`): unbound = binding of references this check has not
     bound (the bytes differ only at those references)
  e  none known: stays a flagged draft (or has no draft yet: `draft` = no)
Writes rebuild/manifest/flex_menu.csv; the totals per flex are rows whose unit is "(total)"."""
import csv
import collections
import re
import sys

import rebuild as R
from guard import demangle

MAN = R.MANIFEST
OUT = MAN / 'flex_menu.csv'
GUARD = re.compile(r'^#ifdef RA2_NON_MATCHING\b[^\n]*', re.M)
DEF = re.compile(r'^[A-Za-z_][^\n;{}()]*?\b((?:[A-Za-z_]\w*::)*~?[A-Za-z_]\w*|operator\s*[^\s(]+)\s*\(', re.M)


def guards(text):
    out = []
    for m in GUARD.finditer(text):
        depth = 0
        for line in re.finditer(r'^[ \t]*#[ \t]*(if|ifdef|ifndef|endif)\b[^\n]*', text[m.start():], re.M):
            if line.group(1).startswith('if'):
                depth += 1
            else:
                depth -= 1
                if depth == 0:
                    out.append((m.group(0), text[m.end():m.start() + line.start()]))
                    break
    return out


def score(label):
    m = re.search(r'(\d+) of (\d+) bytes differ', label) or re.search(r'(\d+) bytes differ', label)
    if m:
        return m.group(1)
    m = re.search(r'best ([\d.]+)', label)
    if m:
        return 'main best %s%%' % m.group(1)
    return ''


def main():
    units = R.load_json(R.UNITS, {})
    tail = list(csv.DictReader(open(MAN / 'tail_buckets.csv', encoding='utf-8', errors='replace')))
    variation = {r['entry'].lower(): r for r in csv.DictReader(open(MAN / 'variation_candidates.csv', encoding='utf-8', errors='replace'))}
    sizes = {}
    for r in csv.DictReader(open(R.ROOT / 'manifests/function_map.csv')):
        sizes[r['address'][2:].lower()] = (r['size'], r['symbol'])
    blocks = collections.defaultdict(list)       # unit -> [(label, body)]
    for u, info in units.items():
        p = R.ROOT / info['source']
        if p.exists():
            blocks[u] = guards(p.read_text(encoding='latin-1'))
    used = set()

    def guard_for(unit, function):
        q = demangle(function) or function
        name = q.split('::')[-1]
        pat = re.compile(r'(^|[\s*&])%s\s*\(' % re.escape(q if '::' in q else name), re.M)
        for i, (label, body) in enumerate(blocks.get(unit, [])):
            for m in pat.finditer(body):
                line = body[body.rfind('\n', 0, m.start()) + 1:body.find('\n', m.end())]
                if not line.rstrip().endswith(';') and not line.startswith(('\t', ' ')):
                    used.add((unit, i))
                    return label
        return ''

    rows = []
    for r in tail:
        rows.append(dict(unit=r['unit'], entry=r['entry'], function=demangle(r['function']) or r['function'],
                         bytes=int(r['bytes']), bucket=r['bucket'], label=guard_for(r['unit'], r['function']),
                         draft='no' if r['bucket'] in ('no_draft', 'text_if0') else 'yes'))
    for u, info in sorted(units.items()):
        body = {x['entry']: x for x in info['rows']}
        for e, d in sorted((info.get('count_sensitive') or {}).items()):
            x = body.get(e, {})
            sym = x.get('symbol', '')
            rows.append(dict(unit=u, entry=e, function=demangle(sym) or sym, bytes=int(x.get('body', 0) or 0),
                             bucket='count_sensitive', label=guard_for(u, sym) or 'count-sensitive', draft='yes'))
    known = {(r['unit'], r['entry']) for r in rows}
    # guarded drafts with no row of their own (no independent bound / unplaced)
    for u in sorted(blocks):
        for i, (label, body) in enumerate(blocks[u]):
            if (u, i) in used or 'count-sensitive' in label:
                continue
            m = re.search(r'\(([0-9a-f]{8}) has no row\)', label)
            fm = DEF.search(body)
            fname = fm.group(1) if fm else ''
            if not fname:
                continue        # a guarded declaration or data block, not a function draft
            e = m.group(1) if m else ''
            if not e:
                a = re.search(r'RA2: 0x([0-9A-Fa-f]{6,8})', body[:400])
                e = a.group(1).lower().zfill(8) if a else ''
            if e and (u, e) in known:
                continue
            size = sizes.get(e, ('', ''))[0] if e else ''
            if 'unplaced' in label or not e:
                bucket = 'unplaced'
            else:
                bucket = 'no_row'
            rows.append(dict(unit=u, entry=e, function=fname, bytes=int(size or 0), bucket=bucket, label=label,
                             draft='yes'))
            known.add((u, e or fname))
    # no draft in the unit yet (no_draft_queue.csv)
    for r in csv.DictReader(open(MAN / 'no_draft_queue.csv', encoding='utf-8', errors='replace')):
        if (r['unit'], r['entry']) in known:
            continue
        rows.append(dict(unit=r['unit'], entry=r['entry'], function=demangle(r['symbol']) or r['symbol'],
                         bytes=int(r['bytes'] or 0), bucket='no_draft (%s)' % r['group'], label='', draft='no'))
        known.add((r['unit'], r['entry']))

    for r in rows:
        flex = []
        if r['entry'].lower() in variation:
            flex.append(('a', 'variation_candidates.csv: ' + variation[r['entry'].lower()].get('main_variation', '')[:160]))
        if 'text is exact' in r['label']:
            flex.append(('a', "lane's find: the text is exact, some forms have no reference text (guard label)"))
        if r['bucket'] == 'exact_when_open':
            flex.append(('b', 'exact with every guard of the unit open'))
        if r['bucket'] == 'count_sensitive':
            flex.append(('c', 'exact under a declaration-count window (units.json count_sensitive)'))
        if r['bucket'] == 'unbound':
            flex.append(('d', 'binding allowance: differs only at references this check has not bound'))
        if not flex:
            if r['draft'] == 'no':
                note = 'no draft yet'
            elif r['bucket'] == 'no_row':
                note = 'no row of its own yet (needs an independent bound, then an exact draft); bytes = main\'s size if main has the row'
            elif r['bucket'] == 'unplaced':
                note = 'no row of the original matches the draft yet (unplaced; bytes unknown)'
            else:
                note = 'stays a flagged draft'
            flex.append(('e', note))
        seen = []
        for f, _ in flex:
            if f not in seen:
                seen.append(f)
        r.update(flex=flex[0][0], flex_note=flex[0][1], also=' '.join(seen[1:]), best=score(r['label']))

    rows.sort(key=lambda r: (r['flex'], r['unit'], r['entry'], r['function']))
    cols = ['unit', 'entry', 'function', 'bytes', 'bucket', 'best', 'flex', 'flex_note', 'also', 'draft']
    tot = collections.OrderedDict((f, [0, 0]) for f in 'abcde')
    for r in rows:
        tot[r['flex']][0] += 1
        tot[r['flex']][1] += r['bytes']
    nod = [r for r in rows if r['draft'] == 'no']
    if '--write' in sys.argv:
        with open(OUT, 'w', newline='', encoding='utf-8') as f:
            w = csv.DictWriter(f, cols, extrasaction='ignore', lineterminator='\n')
            w.writeheader()
            for r in rows:
                w.writerow(r)
            for k, (n, b) in tot.items():
                w.writerow(dict(unit='(total)', entry='', function='flex %s: %d functions' % (k, n), bytes=b,
                                bucket='', best='', flex=k, flex_note='', also='', draft=''))
            w.writerow(dict(unit='(total)', function='no draft yet: %d functions' % len(nod),
                            bytes=sum(r['bytes'] for r in nod), flex='e', draft='no'))
    for k, (n, b) in tot.items():
        print('flex %s: %4d functions %8d B' % (k, n, b))
    print('no draft yet (within e): %d functions %d B' % (len(nod), sum(r['bytes'] for r in nod)))
    print('rows %d' % len(rows))


if __name__ == '__main__':
    main()
