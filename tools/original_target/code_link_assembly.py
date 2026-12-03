"""Build the MASM objects needed by a native code-only link.

Pass a native original-target config and an output directory. The assembly.rsp
written there lists the objects for LINK.EXE. Revised procedures are selected
by the same allowlist the original-target build uses.
"""
import argparse
import hashlib
import json
from pathlib import Path
import re
import subprocess


MODULES = (
    'cmathstuff', 'detproc', 'isoasm', 'smartdeform_', 'unvq_asm',
    'vqa_sos', 'vqa_uncomp', 'winasm',
)


def verify_file(path, expected):
    raw = path.read_bytes()
    for content in (raw, raw.replace(b'\r\n', b'\n')):
        if hashlib.sha256(content).hexdigest() == expected:
            return
    raise ValueError(f'{path} differs from the pinned input')


def procedure(source, name):
    symbol = re.escape(name)
    pattern = rf'^[ \t]*{symbol}[ \t]+proc\b.*?^[ \t]*{symbol}[ \t]+endp[^\n]*'
    matches = list(re.finditer(pattern, source, re.I | re.M | re.S))
    if len(matches) != 1:
        raise ValueError(f'Expected one definition of {name}, found {len(matches)}')
    return matches[0]


def linked_source(root, module, manifest, output):
    archive = root / 'asm' / (module + '.asm')
    revised_path = 'asm/ra2asm/' + module + '.asm'
    symbols = manifest['revised']['allowlist'].get(revised_path)
    if not symbols:
        return archive

    text = archive.read_text(encoding='latin1')
    revised = (root / revised_path).read_text(encoding='latin1')
    for symbol in symbols:
        original = procedure(text, symbol[1:])
        replacement = procedure(revised, symbol[1:]).group()
        if module == 'detproc':
            replacement = replacement.replace('DAT_0084E864', 'CPUModel')
        if module == 'winasm':
            # The revised voxel module aligns the entries and their tail fill.
            replacement = 'align 32\n' + replacement + '\nalign 32'
        text = text[:original.start()] + replacement + text[original.end():]

    if module == 'detproc':
        # The RA2 byte sits between CPUType and VendorID. The revised detector
        # writes that byte. The C caller reads it from Get_CPU_Type.
        for pattern, addition in (
            (r'^externdef\s+C\s+CPUType:byte', 'externdef C CPUModel:byte'),
            (r'^CPUType[ \t]+db[ \t]+0', 'CPUModel db 0'),
        ):
            text, count = re.subn(pattern, lambda m: m[0] + '\n' + addition,
                                  text, flags=re.I | re.M)
            if count != 1:
                raise ValueError(f'Unexpected CPUType declaration in {archive}')
    path = output / archive.name
    path.write_bytes(text.encode('latin1'))
    return path


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--config', type=Path, required=True)
    parser.add_argument('--out', type=Path, required=True)
    args = parser.parse_args()
    root = Path(__file__).resolve().parents[2]
    output = args.out.resolve()
    output.mkdir(parents=True, exist_ok=True)
    config = json.loads(args.config.read_bytes())
    manifest = json.loads((root / 'manifests/assembly.json').read_bytes())
    assembler = Path(config['assembler_directory']) / 'ML.EXE'
    for name in ('ML.EXE', 'ML.ERR'):
        verify_file(assembler.parent / name, manifest['assembler'][name])
    files = {row['source']: row['source_sha256'] for row in manifest['regions']}
    files.update(manifest['includes'])
    for name, expected in files.items():
        verify_file(root / name, expected)

    objects = []
    for module in MODULES:
        source = linked_source(root, module, manifest, output)
        obj = output / (module + '.obj')
        subprocess.run([str(assembler), *manifest['assembler']['flags'],
                        '/I' + str(root / 'asm'), '/Fo' + str(obj), str(source)],
                       cwd=output, check=True)
        objects.append(obj)
    (output / 'assembly.rsp').write_text(''.join(f'"{p}"\n' for p in objects),
                                         encoding='ascii')


if __name__ == '__main__':
    main()
