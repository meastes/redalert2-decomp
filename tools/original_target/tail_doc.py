#!/usr/bin/env python3
"""tail_doc.py [--write] [--treemap PATH]: docs/TAIL.md, one generated table of the functions left (lane O117, 2026-11-28).

Two counts of "functions left" are in use and the page reconciles them from the same inputs:
- ByteMatch (bytematch.dev, the figure the public page shows): bytematch_report.build_rebuild, the payload the
  landing uploads. Its function set is src-final's frozen treemap (build/treemap.json) over STATUS's in-scope set
  (game code below the CRT, handwritten-assembly ranges, evidenced inline asm and known false rows out); a function
  is matched when the tree's catalog holds its entry and it is not count-sensitive.
- STATUS "parked" (rebuild_census.parked_rows, the one definition parked_tail and progress.csv use): every units.json
  row whose last check is not exact (count-sensitive rows apart) plus every parked draft with no row
  (rebuild_census.parked_no_row: src-final's non_exact functions and the image-derived bounds that are no row).
The main table is ByteMatch's unmatched functions (largest first); under it the STATUS-only functions, each with the
reason ByteMatch leaves it out; then any ByteMatch-only function (none expected). Both totals head the page, so the
page, STATUS and ByteMatch agree by construction at the commit named there. The public page lags by up to an hour
(the landing uploads at most hourly).

Columns: gap from the function's RA2_NON_MATCHING guard note in src/ (bytes by position, instruction lines, hunks; else
the note's byte count; else the unit's last check; else "no draft"); state, held reason and next angle from the
hand-kept manifests/tail_state.csv (unit + entry; a row missing there reads "not yet tried since prep" / "none
written"); Fable attempts = the Fable lanes (f<n>) of manifests/b_log_*.csv naming the entry plus the CSV's
fable_lanes, with the later of the newest such log's commit date and the CSV's last_date; best reference from
manifests/tail_twins.csv; accepted elsewhere = where the function is accepted outside this tree and in what form
(src-final, ra2-decomp, mischa85, RobinDigitalPro; class Elsewhere, from each project's own published lists). CSV rows for functions no longer left are warned about on stderr.

tail_state.csv columns: unit, entry (8 hex digits), function (for the reader), state (attempting | held | open |
empty), lane (the lane attempting), held_on (ruling | matching: why a held row is held), reason (a few words),
fable_lanes (space-separated lanes not in a b_log, e.g. "f124 f136"), last_date (YYYY-MM-DD), next_angle (one line).
Plain words only: no bytes, disassembly or private paths."""
import argparse
import csv
import datetime
import json
import re
import subprocess
import sys
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import bytematch_report as B  # noqa: E402
import catalog_io  # noqa: E402
import rebuild as R  # noqa: E402
import rebuild_census as C  # noqa: E402
import status  # noqa: E402
from guard import demangle  # noqa: E402

ROOT = R.ROOT
OUT = ROOT / 'docs/TAIL.md'
STATE = ROOT / 'manifests/tail_state.csv'
TWINS = ROOT / 'manifests/tail_twins.csv'
NEAR = 100          # "within 100 B": gap by position (or the note's byte count) at most this
# 'open' carries the twin's matched state from tail_twins.csv (lane O148: Recalc read "open, twin unmatched" while
# ra2-decomp had its twin 0x6AA600 matched since 2026-11-20).
STATES = {'attempting': 'attempting', 'held': 'held', 'open': 'open'}


def name_of(symbol, fallback=''):
    if not symbol:
        return fallback
    return demangle(symbol) or symbol


def guard_notes(units, extra):
    """{entry: (label, unit)} of the RA2_NON_MATCHING guards in the units' sources; EXTRA {unit: [{entry, symbol}]} adds
    functions with no row to a unit's candidates (bytematch_report.guard_entry places each guard)."""
    bounded = {int(r['entry'], 16) for info in units.values() for r in info['rows']}
    bounded |= {int(r['entry'], 16) for rows in extra.values() for r in rows}
    out = {}
    for unit, info in units.items():
        source = ROOT / info['source']
        if not source.exists():
            continue
        for label, body in B.guards(source.read_text(encoding='latin-1')):
            entry = B.guard_entry(label, body, info['rows'] + extra.get(unit, []), bounded)
            if entry is not None:
                out.setdefault('%08x' % entry, (label, unit))
    return out


def gap_of(label, last):
    """The gap column: the guard note's measure, else the last check's, else 'no draft'."""
    if label:
        m = re.search(r'(\d[\d,]*) bytes? differs? by position, (\d[\d,]*) instruction lines? in (\d[\d,]*) hunks?', label)
        if m:
            b, l, h = (int(x.replace(',', '')) for x in m.groups())
            return '%s B by position, %d lines, %d hunks' % (format(b, ','), l, h), b
        differing, _ = B.label_differing(label)
        if differing is not None:
            return '%s B differ (note)' % format(differing, ','), differing
        if 'no row of the original matches' in label:
            return 'draft unplaced', None
        return 'draft, gap not stated', None
    if last and last.get('status') == 'differs' and last.get('differing') is not None:
        return '%s B differ (last check)' % format(last['differing'], ','), last['differing']
    if last and last.get('status') == 'missing':
        return 'no draft (not emitted)', None
    return 'no draft', None


def fable_logs():
    """{entry: [(lane, date)]} from manifests/b_log_f*.csv (Fable lanes), dated by each file's last commit."""
    dates = {}
    log = subprocess.run(['git', 'log', '--format=%x00%cs', '--name-only', '--', 'manifests/'],
                         cwd=ROOT, capture_output=True, text=True).stdout
    date = None
    for line in log.splitlines():
        if line.startswith('\0'):
            date = line[1:]
        elif re.match(r'manifests/b_log_f\d+\.csv$', line) and line not in dates:
            dates[line] = date
    out = defaultdict(list)
    for path in sorted((ROOT / 'manifests').glob('b_log_f*.csv')):
        lane = path.stem[len('b_log_'):]
        if not re.match(r'f\d+$', lane):
            continue
        rel = 'manifests/' + path.name
        for r in csv.DictReader(open(path, encoding='utf-8', errors='replace')):
            e = (r.get('entry') or '').strip().lower()
            if re.match(r'[0-9a-f]{8}$', e) and lane not in [l for l, _ in out[e]]:
                out[e].append((lane, dates.get(rel) or ''))
    return out


def lane_key(lane):
    m = re.match(r'[a-z]+(\d+)', lane)
    return int(m.group(1)) if m else 0


def attempts_of(entry, logs, state):
    lanes = dict(logs.get(entry, []))
    for lane in (state.get('fable_lanes') or '').split():
        lanes.setdefault(lane.lower(), '')
    if not lanes:
        return '0'
    last = max(lanes, key=lane_key)
    date = max([d for d in lanes.values() if d] + [state.get('last_date') or ''])
    return '%d (last %s%s)' % (len(lanes), last.upper(), ', ' + date if date else '')


def reference_of(twin):
    if not twin:
        return 'none'
    cls, score = twin.get('twin_class', ''), twin.get('score', '')
    yr = (' YR 0x%s' % twin['yr_entry'].upper().lstrip('0')) if twin.get('yr_entry') else ''
    if cls.endswith('_matched'):
        return 'twin matched (%s%s)' % (cls.split('_')[0], yr)
    if cls.endswith('_unmatched'):
        return 'twin unmatched (%s, score %s%s)' % (cls.split('_')[0], score, yr)
    return 'none (RA2 only)' if cls == 'ra2_only' else 'none'


REFERENCE = ROOT / 'private/reference'
GIBBO = REFERENCE / 'ra2-decomp'                   # gibbo101/ra2-decomp (Yuri's Revenge 1.001): data/progress.csv
MISCHA = REFERENCE / 'mischa85-RedAlert2'          # mischa85/RedAlert2 (our exact 1.006 game.exe): config/ra2-1.006
ROBIN = REFERENCE / 'robin-ra2-1001-decomp'        # RobinDigitalPro/ra2-1001-decomp (RA2 1.001 repack)


def checkout_commit(path):
    """Short commit of the reference checkout at PATH (read from its .git, no git process), or '?'."""
    git = Path(path) / '.git'
    try:
        head = (git / 'HEAD').read_text().strip()
        if not head.startswith('ref: '):
            return head[:7]
        ref = head[5:]
        if (git / ref).exists():
            return (git / ref).read_text().strip()[:7]
        for line in (git / 'packed-refs').read_text().splitlines():
            if line.endswith(' ' + ref):
                return line.split()[0][:7]
    except OSError:
        pass
    return '?'


def function_body(text, name, params=None):
    """The text of the definition of NAME ('Class::Method', 'Function' or 'Template<T>::Method') in TEXT, or None: a
    line that opens with a definition head of NAME (not a declaration), to its closing brace. PARAMS (the parameter
    text of an overload, e.g. 'NoInitClass const &') picks the definition whose parameters carry those words."""
    from guard import body_end
    pattern = re.compile(r'^[^\n;/]*?(?<![\w:])%s\s*\(' % re.escape(name), re.M)
    found = []
    for m in pattern.finditer(text):
        brace, semi = text.find('{', m.end()), text.find(';', m.end())
        if brace < 0 or (0 <= semi < brace and ':' not in text[m.end():semi].split(')')[-1]):
            continue
        found.append((text[m.end():brace], text[m.start():body_end(text, brace)]))
    if params is not None:
        words = re.findall(r'\w+', params) or ['void']
        for head, body in found:
            have = re.findall(r'\w+', head.split(')')[0]) or ['void']
            if all(w in have for w in words):
                return body
    return found[0][1] if found else None


def robin_form(body, text):
    """The notable parts of a matched function's form in RobinDigitalPro's text, from his own labels: inline __asm,
    lines labelled INFERRED or STEERING, statements VC6 deletes (`x += 0`), and called file-local inline wrappers
    whose label says INFERRED or STEERING."""
    forms = []
    if re.search(r'\b_?_asm\b', body):
        forms.append('C++ with inline __asm')
    inferred = [l for l in body.splitlines() if 'INFERRED' in l]
    if inferred:
        named = sum(1 for l in inferred if re.match(r'\s*[\w:<>]+(?:\s*[&*])?\s+[&*]?\w+\s*=', l))
        forms.append('%d INFERRED named locals' % named if named else 'INFERRED lines')
    if re.search(r'STEERING', body, re.I):
        forms.append('lines he labels steering')
    for m in re.finditer(r'\b(\w+)\s*\+=\s*0\s*;', body):
        forms.append('`%s += 0`' % m.group(1)); break
    for helper in sorted(set(re.findall(r'\b([A-Z]\w+)\s*\(', body))):
        d = re.search(r'((?://[^\n]*\n)+)static\s+inline\s+[^\n(]*\b%s\s*\(' % re.escape(helper), text)
        if d and re.search(r'INFERRED|STEERING', d.group(1)):
            label = ('inferred ' if 'INFERRED' in d.group(1) else '') + helper + ' wrapper'
            forms.append(label + (' he labels steering' if 'STEERING' in d.group(1) else ''))
    return ', '.join(forms)


def scope_key(symbol):
    """An MSVC symbol's name and scope without its signature ('?Set_Map_Dimensions@MapClass'), or None."""
    return symbol.split('@@')[0] if symbol and symbol.startswith('?') and '@@' in symbol else None


class Elsewhere:
    """The "accepted elsewhere" column (lane O136): where each function left here is accepted outside this tree, and in
    what form, computed from the sources each project publishes:
    - src-final: the frozen catalog manifests/original_target (src-final's tree, read-only) holds the entry; its unit's
      per-unit RA2_ switches (manifests/original_target/modules), a count-calibrated or evidenced-inline-asm flag, and
      the name it used when that differs from ours.
    - ra2-decomp (gibbo101, YR 1.001): the YR twin (manifests/tail_twins.csv yr_entry) is in data/progress.csv:
      MATCH (C++ text) or RECONSTRUCTED (binary-derived text, e.g. src/ra2asm .asm).
    - mischa85 (our exact 1.006 image): config/ra2-1.006/functions.csv states the entry matched (src/ code, or a
      function of the Tiberian Sun reconstruction).
    - RobinDigitalPro (RA2 1.001 repack): metadata/level2_functions.json places the function by symbol (or by its
      qualified name when that is unique); docs/inventory.csv lists only his unmatched functions, so a function absent
      from it, from metadata/level2_near_equal.json and from docs/DEFERRED_TO_END.md is matched there (its notable form
      from his labels, robin_form); one listed reads near miss.
    A reference that is not checked out contributes nothing."""

    def __init__(self):
        self.final, self.switches = {}, {}
        try:
            cat = catalog_io.load(ROOT / 'manifests/original_target', references=False)
            self.final = {int(r['entry']): r for r in cat['regions']}
        except (OSError, SystemExit, ValueError):
            pass
        for p in (ROOT / 'manifests/original_target/modules').glob('*.json'):
            m = json.loads(p.read_text())
            if m.get('source'):
                self.switches[m['source']] = [s for s in m.get('switches') or [] if s.startswith('RA2_')]
        self.gibbo = {}
        path = GIBBO / 'data/progress.csv'
        if path.exists():
            self.gibbo = {int(r['address'], 16): r for r in csv.DictReader(open(path))}
        self.mischa, self.mischa_names = {}, {}
        path = MISCHA / 'config/ra2-1.006/functions.csv'
        if path.exists():
            self.mischa = {int(r['address'], 16): r['evidence'] for r in csv.DictReader(open(path))}
        path = MISCHA / 'config/ra2-1.006/names.csv'
        if path.exists():
            self.mischa_names = {int(r['address'], 16): r['symbol'] for r in csv.DictReader(open(path))}
        self.robin, self.robin_names, self.robin_open, self.robin_texts = {}, defaultdict(list), {}, {}
        self.robin_scopes = defaultdict(list)
        path = ROBIN / 'metadata/level2_functions.json'
        if path.exists():
            functions = json.loads(path.read_text())
            for r in csv.DictReader(open(ROBIN / 'docs/inventory.csv')):     # his unmatched functions
                if r['decorated_symbol']:
                    functions.append(dict(rva=r['rva'], tu=r['tu'].split('|')[0].strip(), symbol=r['decorated_symbol'],
                                          name=r['name']))
            for f in functions:
                if f['symbol'] in self.robin:
                    continue
                self.robin[f['symbol']] = f
                self.robin_scopes[scope_key(f['symbol'])].append(f)
                if f.get('name') and not f['name'].startswith('?'):
                    self.robin_names[f['name'].split('(')[0].strip()].append(f)
                q = demangle(f['symbol'])
                if q and q != f.get('name'):
                    self.robin_names[q].append(f)
            for r in csv.DictReader(open(ROBIN / 'docs/inventory.csv')):
                status_word = r['source_status'].replace('_', ' ')
                b = '%s B' % format(int(r['differing_bytes']), ',') if r['differing_bytes'].isdigit() else ''
                self.robin_open[int(r['rva'], 16)] = ', '.join(
                    x for x in ('' if status_word == 'near miss' else 'his inventory: ' + status_word, b) if x)
            near = ROBIN / 'metadata/level2_near_equal.json'
            for f in (json.loads(near.read_text())['functions'] if near.exists() else []):
                self.robin_open.setdefault(int(f['rva'], 16), 'his inventory: near equal, %s B' % f.get('diff_bytes', '?'))
            deferred = ROBIN / 'docs/DEFERRED_TO_END.md'
            for m in re.finditer(r'\b0x([0-9a-f]{5,6})\b', deferred.read_text() if deferred.exists() else ''):
                if int(m.group(1), 16) < 0x400000:                       # his RVAs (image base 0x400000)
                    self.robin_open.setdefault(int(m.group(1), 16), 'his DEFERRED_TO_END.md')
        self.commits = {k: checkout_commit(p) for k, p in (('ra2-decomp', GIBBO), ('mischa85', MISCHA),
                                                           ('RobinDigitalPro', ROBIN))}

    def robin_function(self, symbols):
        for s in symbols:
            if s in self.robin:
                return self.robin[s]
        for s in symbols:                                  # same name and scope, another signature (e.g. Rect/TRect)
            hits = {f['rva']: f for f in self.robin_scopes.get(scope_key(s), [])}
            if len(hits) == 1:
                return next(iter(hits.values()))
        for s in symbols:
            q = demangle(s) if s.startswith(('?', '_')) else None
            hits = {f['rva']: f for f in self.robin_names.get(q or '', [])}
            if len(hits) == 1:
                return next(iter(hits.values()))
        return None

    def robin_text(self, tu):
        if tu not in self.robin_texts:
            p = ROBIN / tu
            self.robin_texts[tu] = p.read_text(encoding='latin-1') if p.exists() else ''
        return self.robin_texts[tu]

    def of(self, entry, symbols, twin):
        a = int(entry, 16)
        symbols = [s for s in symbols if s]
        if a in self.mischa_names:
            symbols.append(self.mischa_names[a])
        yr = int(twin['yr_entry'], 16) if twin and twin.get('yr_entry') else None
        if yr in self.gibbo:
            symbols.append(self.gibbo[yr]['symbol'])
        out = []
        r = self.final.get(a)
        if r:
            notes = [r['source'].split('/')[-1]]
            sw = self.switches.get(r['source'])
            if sw:
                notes.append('per-unit switch%s %s' % ('es' if len(sw) > 1 else '', ' '.join(sw)))
            if r.get('count_calibrated'):
                notes.append('count-calibrated')
            if r.get('inline_asm'):
                notes.append('inline asm %s' % r['inline_asm'])
            if symbols and r['symbol'] != symbols[0]:
                notes.append('as %s' % name_of(r['symbol']))
            out.append('src-final (%s)' % '; '.join(notes))
        g = self.gibbo.get(yr)
        if g:
            kind = (twin.get('twin_class') or '').split('_')[0]
            form = ('binary-derived %s' % g['source']) if g['result'] == 'RECONSTRUCTED' else g['source']
            out.append('ra2-decomp YR twin 0x%X (%s%s)' % (yr, kind + ', ' if kind else '', form))
        ev = self.mischa.get(a, '')
        if ev.endswith(', matched'):
            m = re.match(r'code of (src/\S+), matched', ev)
            out.append('mischa85 (%s)' % (m.group(1) if m else ev[:-len(', matched')]))
        f = self.robin_function(symbols) if self.robin else None
        if f:
            rva = int(f['rva'], 16)
            if rva in self.robin_open:
                out.append('RobinDigitalPro near miss' + (' (%s)' % self.robin_open[rva] if self.robin_open[rva] else ''))
            else:
                text = self.robin_text(f['tu'])
                name, params = f['name'], None
                if name.startswith('?'):
                    name = demangle(f['symbol']) or ''
                elif '(' in name:
                    name, params = name.split('(', 1)[0].strip(), name.split('(', 1)[1].rsplit(')', 1)[0]
                body = function_body(text, name, params) if text and name else None
                form = robin_form(body, text) if body else ''
                if f['tu'].endswith('.asm'):
                    form = 'assembly ' + f['tu'].split('/')[-1]
                out.append('RobinDigitalPro (%s)' % (form or 'matched'))
        return '; '.join(out) or 'none'


def why_not_bytematch(entry, unit, treemap, inscope, accepted, sensitive, asm):
    a = int(entry, 16)
    if a not in treemap:
        return ('not a function of src-final\'s frozen treemap (ByteMatch\'s function list); its bytes sit in the '
                'unplaced/outside_inventoried_functions remainder, which counts no functions')
    if a >= status.CRT_START:
        return 'at or above the C runtime start: out of ByteMatch\'s in-scope set'
    if status.inside(a, asm):
        return 'inside a handwritten-assembly or evidenced inline-asm range: out of ByteMatch\'s in-scope set'
    if a not in inscope:
        return 'a known false row: out of ByteMatch\'s in-scope set'
    if a in accepted and a not in sensitive:
        return ('the catalog holds the row (ByteMatch counts it matched) but the unit\'s last check finds it not exact: '
                'a check older than a header change; run rebuild.py check %s' % (unit or 'UNIT'))
    return 'unexplained: check bytematch_report.build_rebuild'


def cell(text):
    return str(text).replace('|', '\\|').replace('\n', ' ')


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--write', action='store_true', help='write docs/TAIL.md (default: print it)')
    ap.add_argument('--treemap', type=Path, default=ROOT / 'build/treemap.json',
                    help="src-final's frozen treemap (the landing's upload uses the main checkout's build/treemap.json)")
    args = ap.parse_args()

    units = R.load_json(R.UNITS, {})
    treemap_rows = json.loads(args.treemap.read_text())
    _report, total, sources, _uncovered = B.build_rebuild(treemap_rows, ROOT)
    bm = {s['entry']: s for s in sources}
    parked = {r['entry']: r for r in C.parked_rows()}

    twins = {r['entry']: r for r in csv.DictReader(open(TWINS))} if TWINS.exists() else {}
    unit_of = {}
    for e, r in parked.items():
        unit_of[e] = r['unit'] or (twins.get(e) or {}).get('unit') or None
    for e in bm:
        if e not in unit_of:
            a = int(e, 16)
            unit_of[e] = next((u for u, info in units.items()
                               if any(int(r['entry'], 16) == a for r in info['rows'])), None)
    for e, u in list(unit_of.items()):
        if not u:
            a = int(e, 16)
            unit_of[e] = next((u2 for u2, info in units.items() if info.get('range')
                               and int(info['range'][0], 16) <= a < int(info['range'][1], 16)), None)
    extra = defaultdict(list)
    for e, r in parked.items():
        symbol = r['symbol'] or (twins.get(e) or {}).get('function')
        if not r['row'] and symbol:
            for u in ([unit_of[e]] if unit_of.get(e) else units):    # a function with no unit: any unit's guard
                extra[u].append(dict(entry=e, symbol=symbol))
    notes = guard_notes(units, extra)
    for e, (_label, u) in notes.items():
        unit_of[e] = unit_of.get(e) or u

    states = {}
    if STATE.exists():
        for r in csv.DictReader(open(STATE, encoding='utf-8')):
            states[r['entry'].strip().lower()] = r
    logs = fable_logs()
    elsewhere = Elsewhere()

    tree_catalog = catalog_io.load(catalog_io.locate_tree(ROOT), references=False)
    tm = {r['entry']: r for r in treemap_rows}
    inscope = {r['entry'] for r in B.in_scope(treemap_rows, tree_catalog)}
    tree_regions = tree_catalog['regions']
    accepted = {r['entry'] for r in tree_regions}
    tree_units = len({r['source'] for r in tree_regions})
    sensitive = {int(e, 16) for info in units.values() for e in (info.get('count_sensitive') or {})}
    asm = B.asm_ranges(tree_catalog)

    def row(e):
        p, s, st = parked.get(e), bm.get(e), states.get(e, {})
        tm_name = (tm.get(int(e, 16)) or {}).get('name') or ''
        symbol = (p or {}).get('symbol') or (twins.get(e) or {}).get('function') or tm_name
        name = name_of(symbol, 'FUN_%s' % e)
        body = p['body'] if p else s['bytes']
        gap, gap_b = gap_of((notes.get(e) or (None, None))[0], (p or {}).get('last'))
        state = STATES.get((st.get('state') or '').strip(), 'not yet tried since prep')
        if state == 'open':
            cls = (twins.get(e) or {}).get('twin_class', '')
            state = 'open, twin %s' % ('matched' if cls.endswith('_matched') else
                                       'unmatched' if cls.endswith('_unmatched') else 'none')
        if st.get('state') == 'attempting' and st.get('lane'):
            state = 'attempting (%s)' % st['lane']
        elif st.get('state') == 'held':
            state = 'held on %s: %s' % (st.get('held_on') or 'matching', st.get('reason') or 'reason not written')
        elif st.get('state') == 'open' and st.get('reason'):
            state = '%s: %s' % (state, st['reason'])
        return dict(entry=e, name=name, unit=unit_of.get(e) or '-', body=body, gap=gap, gap_b=gap_b, state=state,
                    held_ruling=st.get('state') == 'held' and st.get('held_on') == 'ruling',
                    attempts=attempts_of(e, logs, st), ref=reference_of(twins.get(e)),
                    elsewhere=elsewhere.of(e, [(p or {}).get('symbol'), (twins.get(e) or {}).get('function'), tm_name],
                                           twins.get(e)),
                    angle=(st.get('next_angle') or '').strip() or 'none written')

    main_rows = sorted((row(e) for e in bm), key=lambda r: (-r['body'], r['entry']))
    status_only = sorted((row(e) for e in parked if e not in bm), key=lambda r: (-r['body'], r['entry']))
    bm_only = [r for r in main_rows if r['entry'] not in parked]
    for r in status_only:
        r['why'] = why_not_bytematch(r['entry'], r['unit'], tm, inscope, accepted, sensitive, asm)

    for e, st in sorted(states.items()):
        if e not in bm and e not in parked:
            print('tail_state.csv: %s %s %s is no longer left (neither parked nor unmatched on ByteMatch)'
                  % (st.get('unit', ''), e, st.get('function', '')), file=sys.stderr)

    commit = subprocess.run(['git', 'rev-parse', '--short=10', 'HEAD'], cwd=ROOT, capture_output=True,
                            text=True).stdout.strip()
    today = datetime.datetime.now(datetime.timezone.utc).strftime('%Y-%m-%d %H:%MZ')
    allrows = main_rows + status_only

    def totals(rs):
        return (len(rs), sum(r['body'] for r in rs), sum(1 for r in rs if r['gap_b'] is not None and r['gap_b'] <= NEAR),
                sum(1 for r in rs if r['held_ruling']))
    bn, bb, bnear, bheld = totals(main_rows)
    pn, pb, pnear, pheld = totals([r for r in allrows if r['entry'] in parked])
    large = sum(1 for r in allrows if r['entry'] in parked and r['body'] >= C.LARGE)

    out = ['# Functions left', '',
           'Generated by `tools/original_target/tail_doc.py --write` on %s from commit %s (inputs: units.json and the '
           'last checks, the catalog, src-final\'s frozen treemap, the guard notes in src/, manifests/tail_state.csv, '
           'manifests/tail_twins.csv, manifests/b_log_*.csv). Do not edit by hand: edit tail_state.csv and regenerate.'
           % (today, commit), '',
           '| measure | functions | bytes | within %d B | held on a ruling |' % NEAR, '|---|---|---|---|---|',
           '| ByteMatch unmatched (the upload at this commit, over ByteMatch\'s function list, src-final\'s frozen treemap: '
           '%s of %s functions matched, %s of %s units complete; STATUS\'s Accepted line counts this tree\'s catalog '
           'instead, %s functions in %d units) | %d | %s | %d | %d |'
           % (format(total['matched_functions'], ','), format(total['total_functions'], ','), total['complete_units'],
              total['total_units'], format(len(tree_regions), ','), tree_units, bn, format(bb, ','), bnear, bheld),
           '| STATUS parked (%d of 1 KB or more) | %d | %s | %d | %d |' % (large, pn, format(pb, ','), pnear, pheld),
           '| in both | %d | %s | | |' % (len([r for r in main_rows if r['entry'] in parked]),
                                         format(sum(r['body'] for r in main_rows if r['entry'] in parked), ',')),
           '| STATUS only | %d | %s | | |' % (len(status_only), format(sum(r['body'] for r in status_only), ',')),
           '| ByteMatch only | %d | %s | | |' % (len(bm_only), format(sum(r['body'] for r in bm_only), ',')), '',
           'ByteMatch counts src-final\'s in-scope functions the catalog does not hold; STATUS counts every units.json row '
           'not exact in its last check plus the parked drafts with no row. "Within %d B": the gap by position (or the '
           'note\'s byte count) is at most %d. Bytes are STATUS\'s body (the row or image-derived bound); ByteMatch '
           'weighs src-final\'s treemap size, which differs for a few functions. The public page lags by up to an hour.'
           % (NEAR, NEAR), '',
           '"Accepted elsewhere" (tail_doc.Elsewhere): src-final\'s frozen catalog with the unit\'s per-unit switches; '
           'ra2-decomp %s data/progress.csv at the YR twin; mischa85 %s config/ra2-1.006/functions.csv; RobinDigitalPro %s '
           '(RA2 1.001 repack, placed by symbol): matched unless docs/inventory.csv, level2_near_equal.json or '
           'DEFERRED_TO_END.md lists it (near miss), with the notable form from his own labels.'
           % (elsewhere.commits['ra2-decomp'], elsewhere.commits['mischa85'], elsewhere.commits['RobinDigitalPro']), '',
           '## ByteMatch unmatched (%d)' % bn, '',
           '| function | unit | bytes | gap | state | Fable attempts | best reference | accepted elsewhere | next angle |',
           '|---|---|---|---|---|---|---|---|---|']
    for r in main_rows:
        out.append('| %s | %s | %s | %s | %s | %s | %s | %s | %s |' % tuple(cell(x) for x in (
            '%s `%s`' % (r['name'], r['entry']), r['unit'], format(r['body'], ','), r['gap'], r['state'],
            r['attempts'], r['ref'], r['elsewhere'], r['angle'])))
    out += ['', '## In STATUS parked, not on ByteMatch (%d)' % len(status_only), '',
            '| function | unit | bytes | why ByteMatch leaves it out | gap | state | Fable attempts | best reference | accepted elsewhere | next angle |',
            '|---|---|---|---|---|---|---|---|---|---|']
    for r in status_only:
        out.append('| %s | %s | %s | %s | %s | %s | %s | %s | %s | %s |' % tuple(cell(x) for x in (
            '%s `%s`' % (r['name'], r['entry']), r['unit'], format(r['body'], ','), r['why'], r['gap'], r['state'],
            r['attempts'], r['ref'], r['elsewhere'], r['angle'])))
    if bm_only:
        out += ['', '## On ByteMatch, not in STATUS parked (%d)' % len(bm_only), '',
                'Unmatched on ByteMatch because the catalog lacks the entry, but every units.json row there is exact in '
                'its last check (or the function is count-sensitive): ' +
                ', '.join('%s `%s`' % (r['name'], r['entry']) for r in bm_only) + '.']
    text = '\n'.join(out) + '\n'
    if args.write:
        OUT.write_text(text)
        print('%s: ByteMatch %d unmatched / %s B, STATUS parked %d / %s B (%d STATUS only, %d ByteMatch only)'
              % (OUT.relative_to(ROOT), bn, format(bb, ','), pn, format(pb, ','), len(status_only), len(bm_only)))
    else:
        sys.stdout.write(text)


if __name__ == '__main__':
    main()
