#!/usr/bin/env python3
"""Re-file one original translation unit into one source (Route A, docs/DECISIONS.md).

    refile_unit.py unit-map --from FUNCTIONS.json      write manifests/original_target/unit_map.json
    refile_unit.py list [--top N]                      units by accepted bytes, with their canonical group
    refile_unit.py plan UNIT                           what `run` would do (no compiler)
    refile_unit.py run UNIT [--form hoist|inplace|verbatim] [--no-joins] [--attempts N]
    refile_unit.py native [--check]                    re-key native path-keyed data after a run
    refile_unit.py causes                              re-state recorded causes: no absolute local paths; refused
                                                       joins that the plan's header-state screen now holds back
    refile_unit.py join UNIT ENTRY                     retry one residual row of a re-filed unit alone
    refile_unit.py maps BUILD_DIR                      module maps from a --keep-intermediates build

The canonical build already compiles each population as one translation unit (its
sources joined in source order). `run` pours a unit's rows of its largest population
(its canonical compile group) into `src/recovered/<unit>.cpp`, functions in address
order, and applies it through apply_rename.py `modules` (one source, several catalog
rows, one population): the population recompiles as one unit, every region must
reproduce its complete original extent, and the strict audit runs as for any batch.
The unit keeps its own header state: its `#define` switches and its includes, in their
original order, gathered into one block at the top with repeats dropped. Names are
unchanged; `// @ref` lines and seed markers are dropped (the population's reference
table already binds every name; the module map carries the addresses).

Nothing blocks (rule 3). When a row no longer matches under the gathered block, the
block is held where the row needs it: lines of later files stay behind that row (an
include block mid-file, recorded in the map with the row that needs it); if that is
not enough, the files up to that row keep their lines in place; when holding stalls
(no new row to hold, no further file to leave in place) the next form keeps every file's
lines in place (the canonical unit text with repeats dropped) and the last is the
canonical text itself. A row that differs even there is not exact in any form: it stays
in its own file as a residual of kind "flipped" with the comparator's reason, and the
remaining rows start again from the first form. No source line is ever re-written to
make a row match. Rows that cannot join the file stay in their existing files and are
listed in the map as residuals with the cause:

  - a row whose file holds `__asm` (evidenced inline assembly keeps its per-file
    attribution);
  - a row of the unit living in another population: it joins only if it is exact
    under the unit's state (same option set, the same frozen bound in the unit's
    inventory pass, no name bound to another address by the unit's own table, and
    the strict comparison after the move, in both populations). A candidate whose file
    brings header state the unit lacks (shared/ghidra_types.hpp, another include, another
    switch) is screened out before any compile and stays "split" with that cause. The map lists a row
    held back before any compile as kind "split" (entry, bytes, holding population:
    the work list for a later script) and one that was moved and differed as kind
    "flipped" with its cause; rows that stay by rule are kind "kept";
  - a row the lane names with --keep ENTRY=CAUSE (for example a native check that
    reads per file and would misread the row inside the unit's file).

Binding precedence is the unit's own: the population's reference table (header
file-statics and the compiler-numbered `$S`/`_$E` names bind to the unit's accepted
relocation targets; apply_rename re-binds renumbered names by content and position).
A joining row adds only names the unit's table does not bind; there is no name-map
binding.

A row whose native fixup cannot be re-keyed into the poured text (its text cannot be made
unique in the module) is found before anything is applied: `run` keeps it in its own file
(kind "kept") and pours the rest again, so the tree is never converted with native data
that no longer applies.

`native` re-keys native/port/fixups.json, native/drafts.json host paths,
native/port/view_layouts.json, native/behaviour_rewrites.json and the path column of
native/data/vtable_views.tsv to the module path and regenerates native/initterm.json,
so the native configure checks stay green. `maps` runs module_ledger.py --write.
"""
import argparse
import collections
import json
from pathlib import Path
import re
import subprocess
import sys
import time

REPOSITORY = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(Path(__file__).resolve().parent))

import apply_rename
import catalog_io

UNIT_MAP = REPOSITORY / 'manifests/original_target/unit_map.json'
MODULES = REPOSITORY / 'manifests/original_target/modules.json'
PENDING = 'build/refile'      # ignored scratch: drafts, specs, apply_rename outputs, moved-path records

SEED_MARKER = ('// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;',
               '// delete this line when editing it by hand.')
REF_LINE = re.compile(r'^\s*//\s*@ref\s+\S+=(?:0x)?[0-9a-fA-F]+\s*$')
DIRECTIVE = re.compile(r'^\s*#\s*(\w+)')
INCLUDE = re.compile(r'^\s*#\s*include\s*(["<][^">]+[">])')
DEFINE = re.compile(r'^\s*#\s*define\s+(\w+)(\()?')
UNDEF = re.compile(r'^\s*#\s*undef\s+(\w+)')
COMPILER_NUMBERED = re.compile(r'^(?:_?\$[ES]\d+|\$T\d+|_\$E\d+)$')


# ----------------------------------------------------------------------------- unit map

def load_unit_map(path=UNIT_MAP):
    """{unit: [entry, ...]} (ints, address order) from the tracked unit map."""
    document = json.loads(Path(path).read_text())
    return {unit: sorted(int(e, 16) for e in entries) for unit, entries in document['units'].items()}


def write_unit_map(functions, target=UNIT_MAP):
    """The salvage assignment (ra2-decomp twin map plus mischa85 unit ranges, build/salvage/ra2decomp
    cols.py: FUNCTIONS.json is its {unit: [{entry: '0x...'}]} output) as a tracked, byte-free map."""
    units = {unit: sorted({'%08x' % int(f['entry'], 16) for f in rows}) for unit, rows in sorted(functions.items())}
    seen = {}
    for unit, entries in units.items():
        for entry in entries:
            if seen.setdefault(entry, unit) != unit:
                raise SystemExit('%s is assigned to %s and %s' % (entry, seen[entry], unit))
    lines = ['{', ' "about": "Original translation unit of each function entry (Route A unit map): the salvage '
             'assignment from the ra2-decomp twin map (build/salvage/ra2decomp/twins_detail.tsv) and mischa85/RedAlert2 '
             'config/ra2-1.006/modules.csv unit ranges; unit names are the original source file stems. Addresses only; '
             'written by tools/original_target/refile_unit.py unit-map.",', ' "units": {']
    lines += ['  %s: [%s]%s' % (json.dumps(unit), ', '.join('"%s"' % e for e in entries),
                                '' if index == len(units) - 1 else ',')
              for index, (unit, entries) in enumerate(units.items())]
    lines += [' }', '}']
    catalog_io.write_text_lf(Path(target), '\n'.join(lines) + '\n')
    return units


# ----------------------------------------------------------------------------- the pour

def split_lines(text):
    """[(kind, text)] for every logical line (a backslash-continued directive is one line).
    kind: include | define | undef (top level only: outside every #if) | ref | marker | other."""
    out, depth = [], 0
    lines = text.split('\n')
    index = 0
    while index < len(lines):
        line = lines[index]
        logical = line
        while logical.rstrip('\r').endswith('\\') and DIRECTIVE.match(logical.split('\n')[0]) and index + 1 < len(lines):
            index += 1
            logical += '\n' + lines[index]
        index += 1
        directive = DIRECTIVE.match(logical)
        kind = 'other'
        if directive:
            word = directive.group(1)
            if word in ('if', 'ifdef', 'ifndef'):
                depth += 1
            elif word == 'endif':
                depth = max(0, depth - 1)
            elif depth == 0 and word in ('include', 'define', 'undef'):
                kind = word
        elif REF_LINE.match(logical):
            kind = 'ref'
        elif logical.strip() in SEED_MARKER:
            kind = 'marker'
        out.append((kind, logical))
    return out


def directive_key(kind, line):
    """What makes two directives repeats of each other: the header an include names; a
    define's or undef's whole text without trailing comment and spacing."""
    if kind == 'include':
        match = INCLUDE.match(line)
        return ('include', match.group(1)) if match else ('include', line.strip())
    bare = re.sub(r'\s*//[^\n]*$', '', line.split('\n')[0]) + line[len(line.split('\n')[0]):]
    return (kind, ' '.join(bare.split()))


def pour(files, form='hoist', held=(), in_place=(), banner=None):
    """One module text from the unit's files.

    files: [(entry, path, text)] in address order. form: 'hoist' gathers each segment's
    top-level include/define/undef lines, in their original order with repeats dropped,
    into a block at the segment's start; a new segment starts after every entry in
    `held` (so no later line moves ahead of that row). A file whose entry is in
    `in_place` (and every file under form 'inplace') keeps its lines where they are,
    repeats dropped. 'verbatim' joins the files unchanged except for the dropped
    `// @ref` and seed-marker lines.
    Returns (text, info): info has blocks [(first entry of the segment, [lines])],
    switches (object-like macro names the unit defines), chunks {path: body text}."""
    seen = set()
    active = {}                 # macro name -> defining key (an #undef makes a later define count again)
    blocks, body_parts, chunks, switches = [], [], {}, []
    segment = None

    def keep(kind, line):
        if form == 'verbatim':
            return True
        key = directive_key(kind, line)
        if kind == 'include':
            if key in seen:
                return False
            seen.add(key)
            return True
        if kind == 'define':
            name = DEFINE.match(line).group(1)
            if active.get(name) == key:
                return False
            active[name] = key
            return True
        name = UNDEF.match(line)
        if name:
            active.pop(name.group(1), None)
        return True

    for index, (entry, path, text) in enumerate(files):
        gather = form == 'hoist' and entry not in in_place
        if form == 'hoist' and (segment is None or (index and files[index - 1][0] in held)):
            segment = dict(first=entry, lines=[], slot=len(body_parts))
            blocks.append(segment)
            body_parts.append(None)         # the block's place
        body = []
        for kind, line in split_lines(text):
            if kind in ('ref', 'marker'):
                continue
            match = DEFINE.match(line)      # (a guarded define counts as a switch too)
            if match and not match.group(2) and match.group(1) not in switches:
                switches.append(match.group(1))
            if kind in ('include', 'define', 'undef'):
                if not keep(kind, line):
                    continue
                if gather:
                    segment['lines'].append(line)
                    continue
            body.append(line)
        chunk = '\n'.join(body).strip('\n')
        chunks[path] = chunk
        body_parts.append(chunk)
    parts = []
    if banner:
        parts.append(banner.rstrip('\n'))
    for index, part in enumerate(body_parts):
        if part is None:
            block = next(b for b in blocks if b['slot'] == index)
            if block['lines']:
                parts.append('\n'.join(block['lines']))
        elif part:
            parts.append(part)
    text = '\n\n\n'.join(parts) + '\n'
    info = dict(blocks=[(b['first'], list(b['lines'])) for b in blocks if b['lines']], switches=switches, chunks=chunks)
    return text, info


def banner_text(unit, population, form):
    return ('// %s.cpp: the original translation unit re-filed as one source (Route A): the accepted\n'
            '// bodies of its canonical compile group in address order, under the unit\'s own header\n'
            '// state (its switches and includes in their original order). The module map\n'
            '// manifests/original_target/modules/%s.json carries the addresses and the rows that\n'
            '// stay in their own files.\n' % (unit, unit))


# ----------------------------------------------------------------------------- planning

def unit_rows(catalog, entries):
    wanted = set(entries)
    return sorted((r for r in catalog['regions'] if r['entry'] in wanted), key=lambda r: r['entry'])


def main_group(rows):
    """The unit's canonical compile group: the (population, option set) holding most of its
    accepted bytes. One population may record two option sets; each compiles as its own unit."""
    weight = collections.Counter()
    for row in rows:
        weight[row['population'], tuple(row['options'])] += row['body_bytes']
    return max(sorted(weight), key=lambda key: weight[key]) if weight else (None, None)


def main_population(rows):
    return main_group(rows)[0]


def plan_unit(catalog, unit, entries, read, modules=None, joins=True, bounds=None):
    """Which rows pour into the unit's file, which may try to join, which stay and why.

    read(path) -> text. bounds(population, row) -> a comparable frozen bound, None when the
    population's inventory pass has no row for it (apply_rename.frozen_bounds); bounds=None
    skips that comparison.
    Returns dict(population, options, members, candidates, residuals, foreign, module)."""
    rows = unit_rows(catalog, entries)
    counts = collections.Counter(r['source'] for r in catalog['regions'])
    module_sources = {item['source'] for item in (modules or {}).values()}
    residuals, members, candidates = [], [], []

    def residual(row, kind, cause):
        residuals.append(residual_row(row, kind, cause))
    free = []
    for row in rows:
        if row['source'] in module_sources or counts[row['source']] > 1:
            residual(row, 'kept', 'already in the module source %s' % row['source'])
        else:
            free.append(row)
    pid, options = main_group(free)
    options = list(options) if options is not None else None
    table = next((r.get('references') or {} for r in free if r['population'] == pid), {})
    separate = pid in {p['id'] for p in catalog.get('populations', []) if p.get('separate_units')}
    for row in free:
        if re.search(r'\b_?_asm\b', read(row['source'])):     # (`__asm` or `_asm`)
            residual(row, 'kept', 'evidenced inline assembly: the row keeps its per-file attribution')
        elif row['population'] == pid and row['options'] == options and separate:
            residual(row, 'kept', '%s compiles each source alone (separate units): no unit file to join' % pid)
        elif row['population'] == pid and row['options'] == options:
            members.append(row)
        elif row['population'] == pid:
            residual(row, 'split', 'held by %s under another option set (%s), a compile group of its own'
                     % (pid, ' '.join(row['options'])))
        elif not joins:
            residual(row, 'split', 'held by %s (joins not tried in this run)' % row['population'])
        elif row['options'] != options:
            residual(row, 'split', 'held by %s under another option set (%s)' % (row['population'], ' '.join(row['options'])))
        elif bounds is not None and (bounds(pid, row) is None or bounds(pid, row) != bounds(row['population'], row)):
            residual(row, 'split', 'frozen in another population\'s inventory pass (%s)' % row['population'])
        else:
            conflict = join_conflict(row, table, read(row['source']))
            if conflict:
                residual(row, 'split', 'held by %s; binding: %s' % (row['population'], conflict))
            else:
                candidates.append(row)
    if candidates:
        # Screen before any compile: a row whose file brings header state the unit lacks
        # (shared/ghidra_types.hpp, another include, another switch) is not attempted.
        state = unit_state([read(r['source']) for r in members], read)
        screened = []
        for row in candidates:
            cause = header_state_cause(read(row['source']), state)
            if cause:
                residual(row, 'split', 'held by %s; %s' % (row['population'], cause))
            else:
                screened.append(row)
        candidates = screened
    if candidates:
        # A join may not empty a population: the catalog keeps no population without rows
        # (apply_rename binds each population through its first row). Its rows stay split.
        sizes = collections.Counter(r['population'] for r in catalog['regions'])
        leaving = collections.Counter(r['population'] for r in candidates)
        emptied = {p for p, n in leaving.items() if n == sizes[p]}
        for row in [r for r in candidates if r['population'] in emptied]:
            residual(row, 'split', 'held by %s; the join would leave that population without rows' % row['population'])
        candidates = [r for r in candidates if r['population'] not in emptied]
    foreign = [r for r in catalog['regions'] if r['population'] == pid and r['options'] == options and
               r['entry'] not in set(entries)]
    return dict(unit=unit, population=pid, options=options, members=members, candidates=candidates,
                residuals=residuals, foreign=len(foreign), module='src/recovered/%s.cpp' % unit)


# An absolute local path: an optional drive, a leading separator at a token start, folders.
# A repo-relative path (src/recovered/x.cpp) has no leading separator and is left alone.
LOCAL_PATH = re.compile(r'(?<![\w.\-])(?:[A-Za-z]:)?[\\/](?:[^\s\\/:]+[\\/])+')


def scrub_cause(text):
    """A recorded cause as it may stand in a tracked manifest: the folders of every absolute
    local path are dropped (the file name stays), so no cause names a checkout, a worktree
    or a home directory; white space is single."""
    return ' '.join(LOCAL_PATH.sub('', text).split())


def restate_causes(modules):
    """Pass every recorded residual and held-row cause of the Route A entries through
    scrub_cause, in place. Returns [(unit, entry, old, new)] for the causes that changed."""
    changed = []
    for unit, item in modules.items():
        if item.get('route') != 'A':
            continue
        for row in item.get('residuals', []) + item.get('held_rows', []):
            new = scrub_cause(row.get('cause', ''))
            if new != row.get('cause', ''):
                changed.append((unit, row['entry'], row['cause'], new))
                row['cause'] = new
    return changed


def unit_state(texts, read):
    """The header state of a unit: the top-level include/define/undef lines of its texts
    (its members' files, or its module source) and the headers they include, transitively.
    read(path) -> text; a path that is not there is skipped."""
    def safe(path):
        try:
            return read(path)
        except (KeyError, OSError):
            return None
    text = '\n'.join(texts)
    return module_state(text, include_names(text, safe))


def header_state_cause(text, state):
    """Why a row's file cannot join a unit as it is, or None: the top-level include/define/
    undef lines it has and the unit's state lacks."""
    own = own_lines(text, state)
    if not own:
        return None
    return 'needs header state the unit does not have: %s' % '; '.join(' '.join(line.split()) for line in own)[:200]


REFUSED_JOIN = 'the unit does not compile or verify with the rows joining from other populations'


def reclassify_refused_joins(modules, read):
    """Re-state rows recorded as "flipped" because a join attempt was refused: under the
    plan's screen a row whose file brings header state its unit lacks is never attempted,
    so it is "split" with that cause. In place, Route A entries only; rows that pass the
    screen stay as they are. Returns [(unit, entry, cause)]."""
    changed = []
    for unit, item in modules.items():
        if item.get('route') != 'A':
            continue
        rows = [r for r in item.get('residuals', []) if r.get('kind') == 'flipped' and r.get('cause', '').startswith(REFUSED_JOIN)]
        if not rows:
            continue
        try:
            state = unit_state([read(item['source'])], read)
        except (KeyError, OSError):
            continue
        for row in rows:
            try:
                cause = header_state_cause(read(row['source']), state)
            except (KeyError, OSError):
                cause = None
            if cause:
                row['kind'] = 'split'
                row['cause'] = scrub_cause('held by %s; %s' % (row['population'], cause))
                changed.append((unit, row['entry'], row['cause']))
    return changed


def residual_row(row, kind, cause):
    """A row of the unit that stays in its own file. kind: 'split' = held by another frozen
    population (entry, bytes and the holding population are what a later script needs to
    pick it up); 'flipped' = not exact when moved into the unit's file; 'kept' = stays by
    rule (evidenced inline assembly, a row already in another module source)."""
    return dict(kind=kind, entry='%08x' % row['entry'], bytes=row['body_bytes'], population=row['population'],
                source=row['source'], cause=scrub_cause(cause))


def join_conflict(row, table, text):
    """Why a row of another population cannot bind under the unit's table, or None.
    The unit's table has precedence: a name the row was accepted with at another address
    (a header file-static of the other unit, another copy of a COMDAT) is a real
    difference, not something to re-bind. Compiler-numbered names are re-bound by
    content and position after the compile (apply_rename), so they never conflict here."""
    own = {}
    for relocation in row.get('relocations') or []:
        own.setdefault(relocation['symbol'], relocation['target'])
    for name, value in re.findall(r'@ref\s+([^\s=]+)=(?:0x)?([0-9a-fA-F]+)', text):
        own.setdefault(name, int(value, 16))
    for name, target in sorted(own.items()):
        if COMPILER_NUMBERED.match(name):
            continue
        if name in table and table[name] != target:
            return '%s is %08x in the unit and %08x in the row\'s population' % (name, table[name], target)
    return None


def join_references(row, table):
    """Names a joining row adds to the unit's table: those the table does not bind
    (never a compiler-numbered name: the fresh compile numbers those)."""
    added = {}
    for name, target in sorted((row.get('references') or {}).items()):
        if name not in table and not COMPILER_NUMBERED.match(name):
            added[name] = target
    for relocation in row.get('relocations') or []:
        name = relocation['symbol']
        if name not in table and not COMPILER_NUMBERED.match(name):
            added.setdefault(name, relocation['target'])
    return added


# ----------------------------------------------------------------------------- native re-key

def rekey_fixups(fixups, moved, module_text, chunks):
    """Re-key native fixups of moved sources to the module path.

    A fixup is a replace-all of `old` in its file; in the module the same text may occur
    in other functions, so each occurrence in the file's own chunk is widened backwards
    by whole lines until it is unique in the module. Fixups apply in list order, so each
    is placed against the text the earlier ones leave (a widened text may hold a line an
    earlier fixup already changed). Returns (new fixups, problems)."""
    out, problems = [], []
    current = module_text
    chunks = dict(chunks)
    for fixup in fixups:
        path = fixup['source']
        if path not in moved:
            out.append(fixup)
            continue
        module, old, new = moved[path], fixup['old'], fixup['new']
        chunk = chunks.get(path, '')
        hits = [m.start() for m in re.finditer(re.escape(old), chunk)]
        if not hits:
            if current.count(old) == 1:       # a gathered line (the include block)
                out.append(dict(fixup, source=module))
                current = current.replace(old, new)
            else:
                problems.append('%s: fixup text %r is not in its part of %s' % (path, old[:50], module))
            continue
        if current.count(old) == len(hits):
            out.append(dict(fixup, source=module))
            current = current.replace(old, new)
            chunks[path] = chunk.replace(old, new)
            continue
        if chunk not in current:
            problems.append('%s: its text is not contiguous in %s' % (path, module))
            continue
        # Last occurrence first: a widened text reaches backwards only, so placing the later
        # occurrences first leaves the earlier ones' positions and context as they are, and
        # the fixups apply in the order they are listed.
        for hit in reversed(hits):
            chunk = chunks[path]
            start = hit
            wide_old, wide_new = old, new
            while current.count(wide_old) != 1 and start > 0:
                previous = chunk.rfind('\n', 0, start - 1)
                start = previous + 1 if previous >= 0 else 0
                wide_old = chunk[start:hit] + old
                wide_new = chunk[start:hit] + new
            if current.count(wide_old) != 1 or chunk.count(wide_old) != 1:
                problems.append('%s: fixup text %r cannot be made unique in %s' % (path, old[:50], module))
                break
            out.append(dict(fixup, source=module, old=wide_old, new=wide_new))
            current = current.replace(wide_old, wide_new)
            chunks[path] = chunk.replace(wide_old, wide_new)
    return out, problems


NATIVE_NOT_UNIQUE = 'native fixup cannot be made unique in the module'


def unplaceable_fixups(fixups, moved, module_text, chunks):
    """{source: cause} for the moved sources whose native fixups cannot be re-keyed into the
    module text (checked before anything is applied; the same placement rekey_native makes:
    the fixups in list order, each against the text the earlier ones leave)."""
    out = collections.OrderedDict()
    text, parts = module_text, dict(chunks)
    for fixup in fixups:
        path = fixup['source']
        if path not in moved:
            continue
        fixed, errors = rekey_fixups([fixup], moved, text, parts)
        if errors:
            detail = errors[0].split(': ', 1)[-1]
            out.setdefault(path, NATIVE_NOT_UNIQUE if 'cannot be made unique' in detail else
                           'native fixup cannot be re-keyed into the module: %s' % detail)
            continue
        for item in fixed:
            text = text.replace(item['old'], item['new'])
            parts[path] = parts.get(path, '').replace(item['old'], item['new'])
    return out


def native_fixups(repository=REPOSITORY):
    path = repository / 'native/port/fixups.json'
    return json.loads(path.read_text())['fixups'] if path.exists() else []


def rekey_native(moved, repository=REPOSITORY, write=True):
    """Re-key native path-keyed data for {old source: module source}; returns (summary, problems)."""
    summary, problems = {}, []
    texts = {module: (repository / module).read_text(errors='replace') for module in set(moved.values())}
    # The chunks as the module holds them: re-derive each file's part from the recorded pour.
    chunks = {}
    for record in sorted((repository / PENDING).glob('*/moved.json')):
        chunks.update(json.loads(record.read_text()).get('chunks', {}))
    path = repository / 'native/port/fixups.json'
    if path.exists():
        raw = path.read_text()
        document = json.loads(raw)
        before = document['fixups']
        # One pass per module over its fixups in list order (they apply in that order);
        # each re-keyed fixup (or the fixups it widens into) keeps its place in the list.
        placed = {}
        for module in sorted(set(moved.values())):
            subset = {p: m for p, m in moved.items() if m == module}
            for index, fixup in enumerate(before):
                if fixup['source'] in subset:
                    placed.setdefault(module, []).append(index)
            pending = [before[i] for i in placed.get(module, [])]
            state_text, state_chunks = texts[module], dict(chunks)
            for index, fixup in zip(placed.get(module, []), pending):
                fixed, errors = rekey_fixups([fixup], subset, state_text, state_chunks)
                problems += errors
                for item in fixed:
                    state_text = state_text.replace(item['old'], item['new'])
                    state_chunks[fixup['source']] = state_chunks.get(fixup['source'], '').replace(item['old'], item['new'])
                placed[module, index] = fixed
        after = []
        for index, fixup in enumerate(before):
            if fixup['source'] in moved:
                after += placed.get((moved[fixup['source']], index), [])
            else:
                after.append(fixup)
        summary['fixups'] = sum(1 for f in before if f['source'] in moved)
        document['fixups'] = after
        if write and summary['fixups'] and not problems:
            # the file's own JSON style (so a re-key changes only the moved rows)
            for style in (dict(indent=1, ensure_ascii=False), dict(indent=1), dict(indent=2, ensure_ascii=False)):
                if json.dumps(dict(document, fixups=before), **style) + '\n' == raw:
                    break
            catalog_io.write_text_lf(path, json.dumps(document, **style) + '\n')
    path = repository / 'native/drafts.json'
    if path.exists():
        text = path.read_text()
        document = json.loads(text)
        count = 0
        for draft in document['drafts']:
            if draft.get('host_source') in moved:
                old = draft['host_source']
                count += 1
                # exact JSON string tokens only, so the file keeps its layout
                text = text.replace('"host_source": %s' % json.dumps(old), '"host_source": %s' % json.dumps(moved[old]))
        summary['draft_hosts'] = count
        if write and count:
            json.loads(text)
            catalog_io.write_text_lf(path, text)
    path = repository / 'native/port/view_layouts.json'
    if path.exists():
        text = path.read_text()
        document = json.loads(text)
        count = 0
        names = collections.Counter()
        for view in document['views']:
            if view['source'] in moved:
                count += 1
                names[(moved[view['source']], view['view'])] += 1
                text = text.replace('"source": %s' % json.dumps(view['source']),
                                    '"source": %s' % json.dumps(moved[view['source']]))
        problems += ['view_layouts.json: view %s is listed %d times for %s' % (view, n, module)
                     for (module, view), n in names.items() if n > 1]
        summary['views'] = count
        if write and count:
            json.loads(text)
            catalog_io.write_text_lf(path, text)
    path = repository / 'native/behaviour_rewrites.json'
    if path.exists():
        text = path.read_text()
        count = 0
        for old, new in moved.items():
            token = json.dumps(old)
            if token in text:
                count += text.count(token)
                text = text.replace(token, json.dumps(new))
        summary['behaviour_rewrites'] = count
        if write and count:
            json.loads(text)
            catalog_io.write_text_lf(path, text)
    path = repository / 'native/data/vtable_views.tsv'
    if path.exists():
        lines = path.read_text().split('\n')
        count = 0
        for index, line in enumerate(lines):
            first, tab, rest = line.partition('\t')
            if tab and first in moved:
                lines[index] = moved[first] + tab + rest
                count += 1
        keys = collections.Counter(tuple(l.split('\t')[:2]) for l in lines if '\t' in l and not l.startswith('#'))
        problems += ['vtable_views.tsv: %s %s is listed %d times' % (k[0], k[1], n) for k, n in keys.items() if n > 1]
        summary['vtable_views'] = count
        if write and count:
            catalog_io.write_text_lf(path, '\n'.join(lines))
    return summary, problems


# ----------------------------------------------------------------------------- run

COMPILE_FAILED = re.compile(r'Compile failed: (\S+)')


def refusal_reason(tail, read_log=None):
    """One line saying why apply_rename refused, fit for a tracked manifest: the compiler's
    first error when the compile failed, otherwise the last log line; folders of local
    paths are dropped either way (a cause never names a checkout or a home directory)."""
    lines = tail.strip().splitlines()
    last = lines[-1] if lines else 'no output'
    failed = COMPILE_FAILED.search(last)
    if failed:
        if read_log is None:
            def read_log(path):
                try:
                    return Path(path).read_text(errors='replace')
                except OSError:
                    return ''
        error = next((line for line in read_log(failed.group(1)).splitlines() if ' error ' in line), None)
        last = 'compile failed: ' + error.strip() if error else 'compile failed'
    return scrub_cause(last)[:200]


def apply_attempt(unit, number, module, text, regions, joins, config_path):
    """One apply_rename.py batch; (ok, misses or None, log tail, seconds)."""
    folder = REPOSITORY / PENDING / unit / ('attempt-%02d' % number)
    if folder.exists():
        raise SystemExit('%s exists (an earlier run of this unit): remove build/refile/%s first' % (folder, unit))
    folder.mkdir(parents=True)
    draft = folder / Path(module).name
    catalog_io.write_text_lf(draft, text)
    item = dict(draft=draft.relative_to(REPOSITORY).as_posix(), regions=['%08x' % e for e in regions])
    if joins:
        item['joins'] = ['%08x' % e for e in joins]
    spec = dict(name='refile-%s-%02d' % (unit, number), modules={module: item})
    catalog_io.write_text_lf((folder / 'spec.json'), json.dumps(spec, indent=1) + '\n')
    started = time.monotonic()
    result = subprocess.run([sys.executable, '-B', str(Path(__file__).with_name('apply_rename.py')),
                             str(folder / 'spec.json'), '--config', str(config_path), '--output', str(folder / 'out')],
                            cwd=REPOSITORY, capture_output=True, text=True)
    seconds = round(time.monotonic() - started, 1)
    catalog_io.write_text_lf((folder / 'apply.log'), result.stdout + result.stderr)
    misses = None
    if (folder / 'out/misses.json').exists():
        misses = json.loads((folder / 'out/misses.json').read_text())
    return result.returncode == 0, misses, (result.stdout + result.stderr)[-1500:], seconds


def after_miss(form, held, in_place, missed, entries, start='hoist'):
    """The next step when rows of the unit itself differ: (form, held, in_place, flipped).
    Gathered form: a row that differs is held; a held row that still differs puts the files up
    to it in place; when neither set grows (holding has stalled) the plainer forms follow:
    every file's lines in place, then the canonical text. Rows that differ in the canonical
    text are not exact in any form: they are returned as flipped (they stay in their own
    files) and the remaining rows start again from `start`."""
    if form == 'hoist':
        fresh = missed - held
        stuck = missed & held
        grown = set(in_place)
        if stuck:
            # Holding the block behind the row was not enough: the files up to it keep their lines.
            last = max(stuck)
            grown |= {e for e in entries if e <= last}
        if not fresh and grown == set(in_place):
            return 'inplace', set(held), grown, set()
        return 'hoist', set(held) | fresh, grown, set()
    if form == 'inplace':
        return 'verbatim', set(held), set(in_place), set()
    return start, set(), set(), set(missed)


def flipped_cause(miss):
    """The recorded cause of a row that is not exact in any form of the unit's text."""
    reason = ' '.join(str(miss.get('reason') or miss.get('status') or 'differs').split())
    return ('not exact in the unit\'s text in any form (one include block, blocks held, lines in '
            'place, canonical text): %s' % reason[:200])


def run(unit, form, joins, attempts, config_path, name=None, keep=None):
    started = time.monotonic()
    config = json.loads(Path(config_path).read_text())
    catalog = catalog_io.load(catalog_io.locate(REPOSITORY))
    units = load_unit_map()
    if unit not in units:
        raise SystemExit('%s: not in %s' % (unit, UNIT_MAP.relative_to(REPOSITORY)))
    modules = json.loads(MODULES.read_text()) if MODULES.exists() else {}
    if unit in modules:
        raise SystemExit('%s is already a module (manifests/original_target/modules.json)' % unit)
    read = lambda path: (REPOSITORY / path).read_text(errors='replace')
    plan = plan_unit(catalog, unit, units[unit], read, modules, joins, apply_rename.frozen_bounds(config))
    module = 'src/recovered/%s.cpp' % (name or unit)
    if (REPOSITORY / module).exists():
        raise SystemExit('%s exists' % module)
    members = plan['members']
    residuals = plan['residuals']
    for row in [r for r in members if r['entry'] in (keep or {})]:
        # Stated by the lane with its cause (e.g. a native check that reads per file).
        members.remove(row)
        residuals.append(residual_row(row, 'kept', keep[row['entry']]))
    if len(members) < 2:
        raise SystemExit('%s: %d row(s) in its canonical group; nothing to re-file' % (unit, len(members)))
    candidates = {r['entry']: r for r in plan['candidates'] if r['entry'] not in (keep or {})}
    by_entry = {r['entry']: r for r in members + plan['candidates']}
    held, in_place, log = set(), set(), []
    start = form
    fixups = native_fixups()
    number = 0
    accepted = None
    while number < attempts:
        number += 1
        rows = sorted(members + list(candidates.values()), key=lambda r: r['entry'])
        files = [(r['entry'], r['source'], read(r['source'])) for r in rows]
        text, info = pour(files, form, held, in_place, banner_text(unit, plan['population'], form))
        # Before anything is applied: a row whose native fixup cannot be re-keyed into this text
        # stays in its own file (kind "kept"), and the rest are poured again. The tree is never
        # converted with native data that no longer applies.
        stuck = unplaceable_fixups(fixups, {r['source']: module for r in rows}, text, info['chunks'])
        if stuck:
            number -= 1
            for row in [r for r in rows if r['source'] in stuck]:
                by_entry.pop(row['entry'], None)
                if candidates.pop(row['entry'], None) is None:
                    members.remove(row)
                held.discard(row['entry'])
                in_place.discard(row['entry'])
                residuals.append(residual_row(row, 'kept', stuck[row['source']]))
                print('  %08x kept in its own file: %s' % (row['entry'], stuck[row['source']]), flush=True)
            if len(members) < 2:
                raise SystemExit('%s: %d row(s) left after native fixups kept rows back; nothing to re-file' % (
                    unit, len(members)))
            continue
        ok, misses, tail, seconds = apply_attempt(unit, number, module, text, [r['entry'] for r in rows if
                                                                             r['entry'] not in candidates],
                                                  sorted(candidates), config_path)
        log.append(dict(attempt=number, form=form, held=['%08x' % e for e in sorted(held)],
                        in_place=len(in_place), joins=len(candidates), ok=ok, seconds=seconds,
                        misses=None if misses is None else [m['entry'] for m in misses]))
        print('attempt %d: form %s, %d held, %d in place, %d joins: %s (%.0fs)' % (
            number, form, len(held), len(in_place), len(candidates),
            'exact' if ok else ('%d rows differ' % len(misses) if misses is not None else 'refused'), seconds), flush=True)
        if ok:
            accepted = (rows, text, info)
            break
        missed = {int(m['entry'], 16) for m in misses or []}
        joined_missed = missed & set(candidates)
        outside = {e for e in missed if e not in by_entry}
        if misses is None:
            # A compile error or another refusal: a join is the first suspect, then the form.
            if candidates:
                for row in candidates.values():
                    residuals.append(residual_row(
                        row, 'flipped', REFUSED_JOIN + ' (attempt %d: %s)' % (number, refusal_reason(tail))))
                candidates = {}
            elif form == 'hoist':
                form = 'inplace'
            elif form == 'inplace':
                form = 'verbatim'
            else:
                raise SystemExit('%s: refused in verbatim form:\n%s' % (unit, tail))
            continue
        if joined_missed or (outside and candidates):
            # A joining row that differs under the unit's state, or whose leaving changes
            # its old population, stays where it is.
            drop = joined_missed or set(candidates)
            for entry in sorted(drop):
                row = candidates.pop(entry)
                cause = ('differs under the unit\'s state' if entry in joined_missed else
                         'its population changes when it leaves (%s)' % ', '.join('%08x' % e for e in sorted(outside)[:4]))
                residuals.append(residual_row(row, 'flipped', cause))
            continue
        if outside:
            # Rows of other units in the same compile group differ: try the next plainer form.
            if form == 'verbatim':
                raise SystemExit('%s: other rows of %s differ even in verbatim form: %s' % (
                    unit, plan['population'], sorted('%08x' % e for e in outside)))
            form = 'inplace' if form == 'hoist' else 'verbatim'
            continue
        form, held, in_place, flipped = after_miss(form, held, in_place, missed, [r['entry'] for r in rows], start)
        if flipped:
            # Not exact in any form: the rows stay in their own files (rule 3) and the rest start again.
            causes = {int(m['entry'], 16): flipped_cause(m) for m in misses}
            for entry in sorted(flipped):
                row = by_entry.pop(entry)
                members.remove(row)
                residuals.append(residual_row(row, 'flipped', causes[entry]))
            print('  %d rows flipped (not exact in any form); %d rows remain' % (len(flipped), len(members)), flush=True)
            if len(members) < 2:
                raise SystemExit('%s: %d row(s) left after %d flipped; nothing to re-file' % (
                    unit, len(members), len(flipped)))
    if accepted is None:
        raise SystemExit('%s: no exact form in %d attempts (see build/refile/%s)' % (unit, attempts, unit))
    rows, text, info = accepted
    joined = [r for r in rows if r['population'] != plan['population']]
    moved = {r['source']: module for r in rows}
    record = dict(unit=unit, module=module, moved=moved, chunks=info['chunks'], attempts=log)
    catalog_io.write_text_lf((REPOSITORY / PENDING / unit / 'moved.json'), json.dumps(record, indent=1) + '\n')
    entry = collections.OrderedDict(source=module, route='A', unit=unit + '.cpp', data=[])
    entry['population'] = plan['population']
    entry['form'] = dict(hoist='one include block', inplace='lines in place', verbatim='canonical text')[form] \
        if not (held or in_place) else 'include blocks held'
    entry['switches'] = info['switches']
    entry['include_blocks'] = [dict(before='%08x' % first, lines=len(lines)) for first, lines in info['blocks']]
    if held:
        entry['held_rows'] = [dict(entry='%08x' % e, cause='differs when the lines of later files are gathered ahead of it')
                              for e in sorted(held)]
    if in_place:
        entry['in_place_through'] = '%08x' % max(in_place)
    entry['joined'] = [dict(entry='%08x' % r['entry'], population=r['population']) for r in joined]
    entry['residuals'] = sorted(residuals, key=lambda r: r['entry'])
    entry['unit_functions'] = len(units[unit])
    modules[unit] = entry
    catalog_io.write_text_lf(MODULES, json.dumps(modules, indent=1) + '\n')
    summary, problems = rekey_native(moved)
    initterm = subprocess.run([sys.executable, '-B', str(REPOSITORY / 'native/tools/initterm_manifest.py')],
                              cwd=REPOSITORY, capture_output=True, text=True)
    summary['initterm'] = 'regenerated' if initterm.returncode == 0 else 'NOT regenerated: run refile_unit.py native'
    seconds = round(time.monotonic() - started, 1)
    report = dict(unit=unit, module=module, population=plan['population'], functions=len(rows),
                  bytes=sum(r['body_bytes'] for r in rows), joined=len(joined), residual_rows=len(residuals),
                  residual_bytes=sum(r['bytes'] for r in residuals),
                  **{kind + '_rows': sum(1 for r in residuals if r['kind'] == kind) for kind in ('split', 'flipped', 'kept')},
                  **{kind + '_bytes': sum(r['bytes'] for r in residuals if r['kind'] == kind) for kind in ('split', 'flipped', 'kept')},
                  switches=len(info['switches']),
                  include_blocks=len(info['blocks']), held=len(held), in_place=len(in_place), form=entry['form'],
                  attempts=number, seconds=seconds, native=summary, native_problems=problems)
    catalog_io.write_text_lf((REPOSITORY / PENDING / unit / 'report.json'), json.dumps(report, indent=1) + '\n')
    print(json.dumps(report, indent=1))
    if problems:
        raise SystemExit('native re-key problems (the exact tree is converted; fix native data by hand):\n  ' +
                         '\n  '.join(problems))


# ----------------------------------------------------------------------------- split rows by cause

# Read-only classification of "split" residuals (status.py's Route A line): what a row's own
# file shows, against the header state of the unit's module. No compile, nothing is written.
SPLIT_CLASSES = (
    ('template', 'template members'),
    ('header_state', 'needs another unit\'s header state'),
    ('stand_in', 'stand-ins'),
    ('emitted', 'emitted by another source'),
    ('separate_units', 'held by a population that compiles each source alone'),
    ('option_set', 'other option set'),
    ('own_population', 'the unit\'s own second population'),
    ('frozen_bound', 'no bound in the unit\'s frozen pass'),
    ('unclassified', 'not yet classified'),
)
FROZEN_BOUND = 'frozen in another population\'s inventory pass'
COMMENT = re.compile(r'//[^\n]*|/\*.*?\*/', re.S)
CONTAINER_SWITCH = re.compile(r'^\w+_IMPLEMENT(?:_\w+)?$')
EXPLICIT_INSTANTIATION = re.compile(r'^[ \t]*template[ \t]+(?:class|struct)[ \t]+\w+[ \t]*<', re.M)
LOCAL_TYPE = re.compile(r'^[ \t]*(?:class|struct)[ \t]+\w+[ \t]*(?::[^;{]*)?\{', re.M)
SEED_NAMESPACE = re.compile(r'^[ \t]*namespace[ \t]+seed_[0-9a-fA-F]{8}\b', re.M)


def place_joined(module_text, entries, chunks, entry, chunk):
    """The module text with `chunk` (the joining row's own text) placed in address order:
    before the part of the first row above `entry`, else at the end. `entries` are the
    module's rows in address order and `chunks` their parts in the same order (the pour's
    record); a part that is no longer found verbatim refuses (returns None)."""
    later = [c for e, c in zip(entries, chunks) if e > entry]
    if not later:
        return module_text.rstrip('\n') + '\n\n\n' + chunk.strip('\n') + '\n'
    at = module_text.find(later[0])
    if at < 0 or module_text.count(later[0]) != 1:
        return None
    return module_text[:at] + chunk.strip('\n') + '\n\n\n' + module_text[at:]


def join_one(unit, entry, config_path):
    """Retry one residual row of a re-filed unit alone (a row dropped together with other
    joins was never tested by itself): the row's text goes into the unit's file in address
    order and the batch runs as any join (apply_rename `joins`: same option set, equal
    frozen bound, the unit's table first, both populations re-verified). Exact: the row
    joins and leaves the residual list. Not exact: the tree is unchanged and the row's
    recorded cause becomes what this attempt showed."""
    modules = json.loads(MODULES.read_text())
    item = modules.get(unit)
    if not item or item.get('route') != 'A':
        raise SystemExit('%s is not a re-filed unit' % unit)
    residual = next((r for r in item.get('residuals', []) if int(r['entry'], 16) == entry), None)
    if residual is None:
        raise SystemExit('%08x is not a residual row of %s' % (entry, unit))
    catalog = catalog_io.load(catalog_io.locate(REPOSITORY))
    module = item['source']
    rows = sorted((r for r in catalog['regions'] if r['source'] == module), key=lambda r: r['entry'])
    row = next(r for r in catalog['regions'] if r['entry'] == entry)
    record_path = REPOSITORY / PENDING / unit / 'moved.json'
    record = json.loads(record_path.read_text()) if record_path.exists() else dict(unit=unit, module=module, moved={}, chunks={})
    chunks = list(record.get('chunks', {}).values())
    entries = [r['entry'] for r in rows]
    if len(chunks) != len(entries):
        if any(e > entry for e in entries):
            raise SystemExit('%s: no pour record to place %08x in address order (re-pour the unit instead)' % (unit, entry))
        chunks = [''] * len(entries)
    module_text = (REPOSITORY / module).read_text(errors='replace')
    text, info = pour([(entry, row['source'], (REPOSITORY / row['source']).read_text(errors='replace'))], 'inplace')
    # (directives the unit's file already holds are repeats there too)
    state = module_state(module_text)
    chunk = '\n'.join(line for kind, line in split_lines(text)
                      if not (kind in ('include', 'define') and directive_key(kind, line) in state)).strip('\n')
    placed = place_joined(module_text, entries, chunks, entry, chunk)
    if placed is None:
        raise SystemExit('%s: the unit\'s file changed since its pour; cannot place %08x' % (unit, entry))
    folder = REPOSITORY / PENDING / unit
    number = 1 + max([int(p.name.split('-')[1]) for p in folder.glob('attempt-*')] or [0])
    ok, misses, tail, seconds = apply_attempt(unit, number, module, placed, entries, [entry], config_path)
    if not ok:
        cause = flipped_cause(next((m for m in misses if int(m['entry'], 16) == entry), misses[0])) if misses else \
            'tried alone, the unit does not compile or verify with it: ' + refusal_reason(tail)
        if misses and all(int(m['entry'], 16) != entry for m in misses):
            cause = 'tried alone: other rows differ when it joins (%s)' % ', '.join(m['entry'] for m in misses[:4])
        residual.update(kind='flipped', cause=scrub_cause(cause))
        catalog_io.write_text_lf(MODULES, json.dumps(modules, indent=1) + '\n')
        print('%s %08x: not exact alone (%.0fs): %s' % (unit, entry, seconds, residual['cause']))
        return False
    item['residuals'] = [r for r in item['residuals'] if r is not residual]
    item.setdefault('joined', []).append(dict(entry='%08x' % entry, population=row['population']))
    catalog_io.write_text_lf(MODULES, json.dumps(modules, indent=1) + '\n')
    record.setdefault('moved', {})[row['source']] = module
    record.setdefault('chunks', {})[row['source']] = chunk
    catalog_io.write_text_lf(record_path, json.dumps(record, indent=1) + '\n')
    summary, problems = rekey_native({row['source']: module})
    subprocess.run([sys.executable, '-B', str(REPOSITORY / 'native/tools/initterm_manifest.py')], cwd=REPOSITORY,
                   capture_output=True, text=True)
    print('%s %08x: joined exact (%.0fs); native %s %s' % (unit, entry, seconds, summary, problems or ''))
    return True


def include_names(text, read, base='src'):
    """Quoted headers a text includes, transitively: names relative to src/ (shared/x.hpp).
    read(path) -> text or None. A name is looked up under src/, then beside the header that
    includes it; a header that is not there is skipped."""
    seen, pending = set(), [(text, '')]
    while pending:
        current, folder = pending.pop()
        for kind, line in split_lines(current):
            match = INCLUDE.match(line) if kind == 'include' else None
            if not match or not match.group(1).startswith('"'):
                continue
            name = match.group(1).strip('"')
            for candidate in (name, (folder + '/' + name) if folder else name):
                if candidate in seen:
                    break
                body = read('%s/%s' % (base, candidate))
                if body is not None:
                    seen.add(candidate)
                    pending.append((body, candidate.rpartition('/')[0]))
                    break
    return sorted(seen)


def module_state(text, closure=()):
    """Directive keys a module text already holds at top level (its header state): every
    include/define/undef line, plus the headers of its include closure (names relative to
    src/, e.g. shared/x.hpp)."""
    keys = {directive_key(kind, line) for kind, line in split_lines(text) if kind in ('include', 'define', 'undef')}
    keys |= {('include', '"%s"' % name) for name in closure}
    return keys


def own_lines(text, state):
    """Top-level include/define/undef lines of a row's file that the unit's state lacks."""
    return [line for kind, line in split_lines(text)
            if kind in ('include', 'define', 'undef') and directive_key(kind, line) not in state]


def split_class(text, state, holder=None):
    """The cause class of one split row, read from its own file (first that applies):
      template      the file sets a container implementation switch (VECTOR_IMPLEMENT_* and the
                    like) or explicitly instantiates a template: one member per file;
      header_state  the file has a top-level include/define/undef line the unit's module does not
                    hold (another switch, another header, shared/ghidra_types.hpp);
      stand_in      placeholder form: the function is written on a type the file defines for
                    itself, or inside a seed namespace;
      emitted       the file holds comments only: the row has no source of its own (an inline
                    constructor, a dynamic initialiser or a compiler-generated destructor that
                    another source of its population emits), so it moves only with its emitter;
      `holder`      else the class read from the holding population (holder_class), if any;
      unclassified  none of these shows."""
    for kind, line in split_lines(text):
        match = DEFINE.match(line) if kind == 'define' else None
        if match and CONTAINER_SWITCH.match(match.group(1)):
            return 'template'
    if EXPLICIT_INSTANTIATION.search(text):
        return 'template'
    if own_lines(text, state):
        return 'header_state'
    if LOCAL_TYPE.search(text) or SEED_NAMESPACE.search(text):
        return 'stand_in'
    if not COMMENT.sub('', text).strip():
        return 'emitted'
    return holder or 'unclassified'


def holder_facts(catalog):
    """What holder_class reads from the catalog: (separate-unit populations, rows per
    population, options per entry)."""
    return ({p['id'] for p in catalog.get('populations', []) if p.get('separate_units')},
            collections.Counter(r['population'] for r in catalog['regions']),
            {r['entry']: list(r['options']) for r in catalog['regions'] if r.get('options') is not None})


def holder_class(row, entry, facts, leaving):
    """The cause class of a split row read from its holding population (first that applies):
      separate_units  the population compiles each source alone (no compile group to join from);
      option_set      the row compiles under another option set than the unit's group;
      own_population  every row of the population is a split row of this unit: the unit's own
                      second compile group, which a join would empty;
      frozen_bound    the recorded cause: the unit's population's frozen inventory pass gives no
                      equal bound for the row (a mixed population of several units);
    else None. `leaving` counts the unit's split rows per population."""
    separate, sizes, options = facts
    population = row.get('population')
    if population in separate:
        return 'separate_units'
    mine = options.get(int(row['entry'], 16)) if isinstance(row.get('entry'), str) else None
    if mine is not None and entry.get('options') is not None and mine != list(entry['options']):
        return 'option_set'
    if population and leaving[population] == sizes[population]:
        return 'own_population'
    if row.get('cause', '').startswith(FROZEN_BOUND):
        return 'frozen_bound'
    return None


def classify_split_rows(entries, read, catalog=None):
    """[(entry, row, class)] for the split residuals of the Route A module entries (each with
    `source` and `residuals`). read(path) -> text or None (a missing file leaves the row
    unclassified). With `catalog` the rows the text does not decide are classed by their
    holding population (holder_class)."""
    facts = holder_facts(catalog) if catalog is not None else None
    out = []
    for entry in entries:
        split = [r for r in entry.get('residuals', []) if r.get('kind') == 'split']
        if not split:
            continue
        module = read(entry['source']) if entry.get('source') else None
        state = module_state(module, include_names(module, read)) if module is not None else None
        leaving = collections.Counter(r.get('population') for r in split)
        for row in split:
            text = read(row['source']) if row.get('source') and state is not None else None
            holder = holder_class(row, entry, facts, leaving) if facts is not None else None
            out.append((entry, row, split_class(text, state, holder) if text is not None else 'unclassified'))
    return out


def split_classes(entries, read, catalog=None):
    """{class: [rows, bytes]} over the split residuals of the Route A module entries
    (classify_split_rows)."""
    out = {key: [0, 0] for key, _ in SPLIT_CLASSES}
    for _, row, key in classify_split_rows(entries, read, catalog):
        out[key][0] += 1
        out[key][1] += row['bytes']
    return out


def list_units(top):
    catalog = catalog_io.load(catalog_io.locate(REPOSITORY), references=False)
    units = load_unit_map()
    modules = json.loads(MODULES.read_text()) if MODULES.exists() else {}
    counts = collections.Counter(r['source'] for r in catalog['regions'])
    lines = []
    for unit, entries in units.items():
        rows = unit_rows(catalog, entries)
        if not rows:
            continue
        free = [r for r in rows if counts[r['source']] == 1]
        pid = main_population(free)
        inside = [r for r in free if r['population'] == pid]
        lines.append((sum(r['body_bytes'] for r in rows), unit, len(rows), pid or '-', len(inside),
                      sum(r['body_bytes'] for r in inside), len({r['population'] for r in rows}),
                      'module' if unit in modules else ''))
    lines.sort(reverse=True)
    print('%-14s %9s %5s %-16s %5s %9s %5s' % ('unit', 'bytes', 'rows', 'group', 'rows', 'bytes', 'pops'))
    for total, unit, count, pid, inside, inside_bytes, pops, flag in lines[:top]:
        print('%-14s %9d %5d %-16s %5d %9d %5d %s' % (unit, total, count, pid, inside, inside_bytes, pops, flag))
    done = [l for l in lines if l[7]]
    print('%d units with accepted rows; %d in module form' % (len(lines), len(done)))


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = parser.add_subparsers(dest='command', required=True)
    p = sub.add_parser('unit-map'); p.add_argument('--from', dest='functions', type=Path, required=True)
    p = sub.add_parser('list'); p.add_argument('--top', type=int, default=40)
    p = sub.add_parser('plan'); p.add_argument('unit'); p.add_argument('--no-joins', action='store_true')
    p = sub.add_parser('run'); p.add_argument('unit')
    p.add_argument('--form', choices=('hoist', 'inplace', 'verbatim'), default='hoist')
    p.add_argument('--no-joins', action='store_true')
    p.add_argument('--attempts', type=int, default=12)
    p.add_argument('--name', help='file stem when it differs from the unit name')
    p.add_argument('--keep', action='append', default=[], metavar='ENTRY=CAUSE',
                   help='leave this row in its own file, listed as a residual of kind "kept" with the cause')
    p = sub.add_parser('native'); p.add_argument('--check', action='store_true')
    sub.add_parser('causes')
    p = sub.add_parser('join'); p.add_argument('unit'); p.add_argument('entry')
    p = sub.add_parser('maps'); p.add_argument('build_dir', type=Path)
    for name in ('plan', 'run', 'native', 'maps', 'join'):
        sub.choices[name].add_argument('--config', type=Path, default=catalog_io.config_path(REPOSITORY),
                                       help='compiler config (default: RA2_CONFIG, else private/original-target.local.json)')
    args = parser.parse_args()
    if args.command == 'unit-map':
        units = write_unit_map(json.loads(args.functions.read_text()))
        print('%d units, %d entries' % (len(units), sum(len(e) for e in units.values())))
    elif args.command == 'list':
        list_units(args.top)
    elif args.command == 'plan':
        config = json.loads(args.config.read_text())
        catalog = catalog_io.load(catalog_io.locate(REPOSITORY))
        modules = json.loads(MODULES.read_text()) if MODULES.exists() else {}
        plan = plan_unit(catalog, args.unit, load_unit_map()[args.unit],
                         lambda path: (REPOSITORY / path).read_text(errors='replace'), modules,
                         not args.no_joins, apply_rename.frozen_bounds(config))
        print(json.dumps(dict(unit=args.unit, population=plan['population'], options=plan['options'],
                              members=len(plan['members']), member_bytes=sum(r['body_bytes'] for r in plan['members']),
                              join_candidates=len(plan['candidates']),
                              join_candidate_bytes=sum(r['body_bytes'] for r in plan['candidates']),
                              other_rows_in_group=plan['foreign'], residuals=plan['residuals']), indent=1))
    elif args.command == 'run':
        keep = {}
        for item in args.keep:
            entry, _, cause = item.partition('=')
            if not cause.strip():
                raise SystemExit('--keep needs ENTRY=CAUSE')
            keep[int(entry, 16)] = cause.strip()
        run(args.unit, args.form, not args.no_joins, args.attempts, args.config, args.name, keep)
    elif args.command == 'native':
        moved = {}
        for record in sorted((REPOSITORY / PENDING).glob('*/moved.json')):
            moved.update(json.loads(record.read_text())['moved'])
        summary, problems = rekey_native(moved, write=not args.check)
        if not args.check:
            subprocess.run([sys.executable, '-B', str(REPOSITORY / 'native/tools/initterm_manifest.py')],
                           cwd=REPOSITORY, check=True)
        print(json.dumps(dict(summary, problems=problems), indent=1))
        raise SystemExit(1 if problems else 0)
    elif args.command == 'causes':
        modules = json.loads(MODULES.read_text(), object_pairs_hook=collections.OrderedDict)
        changed = restate_causes(modules)
        screened = reclassify_refused_joins(modules, lambda path: (REPOSITORY / path).read_text(errors='replace'))
        for unit, entry, cause in screened:
            print('%s %s: flipped -> split: %s' % (unit, entry, cause))
        if screened:
            print('%d refused joins re-stated as split (run `maps` on a kept-intermediates build to refresh the '
                  'module maps)' % len(screened))
        if changed or screened:
            catalog_io.write_text_lf(MODULES, json.dumps(modules, indent=1) + '\n')
        for unit, entry, old, new in changed:
            print('%s %s: %s' % (unit, entry, new))
        # The module maps repeat each unit's residuals: the same re-statement, file by file.
        maps = 0
        for path in sorted((MODULES.parent / 'modules').glob('*.json')):
            entry = json.loads(path.read_text(), object_pairs_hook=collections.OrderedDict)
            if restate_causes({path.stem: entry}):
                catalog_io.write_text_lf(path, json.dumps(entry, indent=1) + '\n')
                maps += 1
        print('%d causes re-stated in modules.json, %d module maps re-stated' % (len(changed), maps))
    elif args.command == 'join':
        raise SystemExit(0 if join_one(args.unit, int(args.entry, 16), args.config) else 1)
    elif args.command == 'maps':
        raise SystemExit(subprocess.call([sys.executable, '-B', str(Path(__file__).with_name('module_ledger.py')),
                                          str(args.build_dir), '--write', '--config', str(args.config)], cwd=REPOSITORY))


if __name__ == '__main__':
    main()
