#!/usr/bin/env python3
"""Objects-only link report: link every compiled unit object, the handwritten-assembly modules and the
library inputs with the pinned VC6 LINK, without original.obj, and report what stays unresolved and what
is defined twice, per symbol. A report, not a gate: the whole-file build stays the acceptance test.

Inputs, in link order:
  - one object per unit of manifests/units.json, compiled fresh with the unit's options (or taken from
    --objects DIR, laid out DIR/<unit>/<unit>.obj as the all-units check driver writes them);
  - the assembly modules of manifests/assembly.json, each archive module with its allowlisted revised
    procedures spliced in (code_link_assembly.linked_source), assembled with the pinned MASM;
  - fastmath_tables.obj from generate_fastmath.py (the five generated tables), assembled the same way;
  - binkw32.lib, a short-import library of the 13 Bink imports, written by ra2-decomp's MIT
    tools/exelink/implib.py from its binkw32.def when private/reference/ra2-decomp is present (LIB /DEF
    would record the no-prefix import type);
  - DXGUID.LIB and the Windows import libraries from the pinned VC98\\LIB.

    python3 tools/original_target/link_objects_only.py                 # compile, assemble, link, report
    python3 tools/original_target/link_objects_only.py --objects DIR   # reuse compiled unit objects
    python3 tools/original_target/link_objects_only.py --json OUT.json # also write the full report

Writes build/link-objects/ (objects, link.rsp, link.log, report.json). Exit status 0 whatever LINK says.
"""
import argparse
import json
import re
import shutil
import subprocess
import sys
import time
from collections import defaultdict
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import build  # noqa: E402
import code_link_assembly  # noqa: E402
from canonical import compiler_arguments  # noqa: E402

ROOT = HERE.parents[1]
UNITS = ROOT / 'manifests/units.json'
ASSEMBLY = ROOT / 'manifests/assembly.json'
CONFIG = ROOT / 'private/original-target.interactive.json'
WORK = ROOT / 'build/link-objects'
EXELINK = ROOT / 'private/reference/ra2-decomp/tools/exelink'
SYSTEM_LIBRARIES = ['kernel32.lib', 'user32.lib', 'gdi32.lib', 'comdlg32.lib', 'winspool.lib', 'advapi32.lib',
                    'shell32.lib', 'ole32.lib', 'oleaut32.lib', 'uuid.lib', 'winmm.lib', 'wsock32.lib',
                    'dsound.lib', 'ddraw.lib', 'dinput.lib', 'imm32.lib', 'version.lib', 'comctl32.lib']
# VC6 prints the undecorated name in quotes and the decorated one in parentheses; a C name stands alone.
SYMBOL = r'(?:"[^"]*" \((?P<dec>[^ )]+)\)|(?P<bare>\S+))'
UNRESOLVED = re.compile(r'^(?P<obj>[^ :]+) : error LNK20(?:01|19): unresolved external symbol ' + SYMBOL)
DUPLICATE = re.compile(r'^(?P<obj>[^ :]+) : error LNK2005: ' + SYMBOL + r' already defined in (?P<other>\S+)')


def compile_all(config, units, folder):
    jobs = []
    for name, info in units.items():
        d = folder / name
        d.mkdir(parents=True, exist_ok=True)
        jobs.append(dict(cwd=d, source=ROOT / info['source'], obj=d / (name + '.obj'), log=d / 'compile.log',
                         returncode=d / 'rc.txt', args=compiler_arguments(info['options'])))
    started = time.monotonic()
    build.compile_units(config, folder, jobs, 'link-objects', parallel=True, timeout=7200)
    print('compiled %d units in %.0fs' % (len(jobs), time.monotonic() - started), flush=True)


def unit_objects(units, folder):
    found, failed = [], []
    for name in units:
        obj = folder / name / (name + '.obj')
        rc = folder / name / 'rc.txt'
        if obj.exists() and (not rc.exists() or rc.read_text().strip() == '0'):
            found.append(obj)
        else:
            failed.append(name)
    return found, failed


def assemble(config, sources, folder):
    """Assemble (name, path) pairs with the pinned MASM under the project's Wine prefix."""
    import assembly_tools as AT
    folder.mkdir(parents=True, exist_ok=True)
    directory = AT.assembler_directory(config)
    for name in ('ML.EXE', 'ML.ERR'):
        shutil.copyfile(directory / name, folder / name)
    for include in (ROOT / 'asm').glob('*.inc'):
        shutil.copyfile(include, folder / include.name)
    env = dict(__import__('os').environ, WINEPREFIX=config['wine_prefix'], WINEDEBUG='-all')
    objects = []
    with build.exclusive_lock(config['lock']):
        for name, path in sources:
            local = folder / (name + '.asm')
            if path.resolve() != local.resolve():
                shutil.copyfile(path, local)
            obj = folder / (name + '.obj')
            obj.unlink(missing_ok=True)
            proc = subprocess.run([config['wine'], 'ML.EXE', *AT.ML_FLAGS, '/Fo' + obj.name, local.name],
                                  cwd=folder, env=env, capture_output=True, text=True, timeout=600)
            (folder / (name + '.log')).write_text((proc.stdout + proc.stderr).replace('\r', ''))
            if proc.returncode != 0 or not obj.exists():
                raise SystemExit('assembler failed on %s: %s' % (name, (proc.stdout + proc.stderr)[-400:]))
            objects.append(obj)
    return objects


def assembly_inputs(config, folder):
    manifest = json.loads(ASSEMBLY.read_text())
    spliced = folder / 'spliced'
    spliced.mkdir(parents=True, exist_ok=True)
    sources = [(Path(s).stem, code_link_assembly.linked_source(ROOT, Path(s).stem, manifest, spliced))
               for s in manifest['sources']]
    table = folder / 'fastmath_tables.asm'
    subprocess.run([sys.executable, '-B', str(HERE / 'generate_fastmath.py'), str(table)], check=True,
                   stdout=subprocess.DEVNULL)
    sources.append(('fastmath_tables', table))
    return assemble(config, sources, folder)


def bink_library(folder):
    if not (EXELINK / 'implib.py').exists():
        print('no %s: the Bink imports stay unresolved' % EXELINK.relative_to(ROOT), flush=True)
        return []
    lib = folder / 'binkw32.lib'
    subprocess.run([sys.executable, '-B', '-I', str(EXELINK / 'implib.py'), str(EXELINK / 'binkw32.def'), str(lib)],
                   check=True, stdout=subprocess.DEVNULL)
    return [lib]


def parse(log):
    unresolved, duplicates = defaultdict(set), defaultdict(set)
    for line in log.splitlines():
        m = UNRESOLVED.match(line.strip())
        if m:
            unresolved[m['dec'] or m['bare']].add(m['obj'])
            continue
        m = DUPLICATE.match(line.strip())
        if m:
            duplicates[m['dec'] or m['bare']].update((m['obj'], m['other']))
    return unresolved, duplicates


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--objects', type=Path, help='compiled unit objects, DIR/<unit>/<unit>.obj')
    parser.add_argument('--json', type=Path, help='also write the report here')
    parser.add_argument('--list', action='store_true', help='print every unresolved and duplicate symbol')
    args = parser.parse_args()
    config = json.loads(CONFIG.read_text())
    units = json.loads(UNITS.read_text())
    WORK.mkdir(parents=True, exist_ok=True)
    folder = args.objects.resolve() if args.objects else WORK / 'obj'
    if not args.objects:
        compile_all(config, units, folder)
    objects, failed = unit_objects(units, folder)
    if failed:
        print('units without an object (left out): %s' % ' '.join(failed), flush=True)
    inputs = WORK / 'inputs'
    asm = assembly_inputs(config, inputs)
    bink = bink_library(inputs)
    lib = Path(config['linker']).parent.parent / 'LIB'
    dxguid = lib / 'DXGUID.LIB'
    out = WORK / 'objects-only.exe'
    out.unlink(missing_ok=True)
    lines = ['/NOLOGO', '/MACHINE:IX86', '/SUBSYSTEM:WINDOWS,4.0', '/BASE:0x400000', '/INCREMENTAL:NO',
             '/ENTRY:WinMainCRTStartup', '/OUT:' + build.win(out), '/LIBPATH:' + build.win(lib)]
    lines += [build.win(p) for p in objects + asm + [dxguid] + bink] + SYSTEM_LIBRARIES
    rsp = WORK / 'link.rsp'
    rsp.write_text(''.join('"%s"\r\n' % l for l in lines))
    command, env = build.wine_invocation(config, WORK, ['"%s" @"%s"' % (build.win(config['linker']), build.win(rsp))],
                                         'link')
    started = time.monotonic()
    with build.exclusive_lock(config['lock']):
        with (WORK / 'link.log').open('w') as output:
            result = subprocess.run(command, cwd=WORK, env=env, stdin=subprocess.DEVNULL, stdout=output,
                                    stderr=subprocess.STDOUT, timeout=1800)
    log = (WORK / 'link.log').read_text(errors='replace')
    unresolved, duplicates = parse(log)
    report = dict(unit_objects=len(objects), units_failed=failed, assembly_objects=[p.name for p in asm],
                  bink_library=bool(bink), link_returncode=result.returncode, linked=out.exists(),
                  seconds=round(time.monotonic() - started, 1),
                  unresolved_count=len(unresolved), duplicate_count=len(duplicates),
                  duplicate_diagnostics=sum(1 for l in log.splitlines() if DUPLICATE.match(l.strip())),
                  unresolved={s: sorted(o) for s, o in sorted(unresolved.items())},
                  duplicates={s: sorted(o) for s, o in sorted(duplicates.items())})
    text = json.dumps(report, indent=1)
    (WORK / 'report.json').write_text(text)
    if args.json:
        args.json.write_text(text)
    print('objects-only link: %d unit objects, %d assembly objects, LINK exit %d%s' % (
        len(objects), len(asm), result.returncode, ', executable written' if out.exists() else ''))
    print('unresolved externals: %d distinct symbols' % len(unresolved))
    print('duplicate definitions: %d distinct symbols (%d LNK2005 diagnostics)' % (
        len(duplicates), report['duplicate_diagnostics']))
    if args.list:
        for s, o in sorted(unresolved.items()):
            print('U %s  %s' % (s, ' '.join(sorted(o))))
        for s, o in sorted(duplicates.items()):
            print('D %s  %s' % (s, ' '.join(sorted(o))))
    print('report: %s' % (WORK / 'report.json').relative_to(ROOT))


if __name__ == '__main__':
    main()
