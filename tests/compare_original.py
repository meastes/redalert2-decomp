#!/usr/bin/env python3
"""Compare native facing state with isolated routines from the supplied base RA2 EXE.
Research only: the application never links Unicorn or executes this executable.
"""
import argparse
import hashlib
import json
import random
import struct
import subprocess
from pathlib import Path
import pefile
from unicorn import Uc, UC_ARCH_X86, UC_MODE_32
from unicorn.x86_const import UC_X86_REG_EAX, UC_X86_REG_ECX, UC_X86_REG_ESP, UC_X86_REG_EIP

EXPECTED = '135a57a026aebd62d80ed71a896ad9b5ab56ada781cdf80be99727849db64743'
ADDRESSES = {'current': 0x4B8700, 'set_desired': 0x4B8550, 'set_current': 0x4B8630,
             'set_rate': 0x4B89B0, 'rotating': 0x4B87B0, 'clockwise': 0x4B87E0,
             'counterclockwise': 0x4B8820, 'frame_counter': 0xA2894C}

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--exe', type=Path, required=True)
    parser.add_argument('--native-vectors', type=Path, default=Path('build/native/native-vectors'))
    parser.add_argument('--report', type=Path, default=Path('private/recovery-report.json'))
    args = parser.parse_args()
    data = args.exe.read_bytes()
    digest = hashlib.sha256(data).hexdigest()
    if digest != EXPECTED:
        raise SystemExit('REFUSED: executable SHA-256 differs. Recover addresses for this exact binary first.')
    pe = pefile.PE(data=data)
    if pe.OPTIONAL_HEADER.ImageBase != 0x400000 or pe.FILE_HEADER.Machine != 0x14c:
        raise SystemExit('Unexpected PE base or architecture')
    u = Uc(UC_ARCH_X86, UC_MODE_32)
    u.mem_map(0x400000, (pe.OPTIONAL_HEADER.SizeOfImage + 4095) & ~4095)
    for section in pe.sections:
        u.mem_write(0x400000 + section.VirtualAddress, section.get_data())
    u.mem_map(0x1000000, 0x20000)
    obj, arg, result, stack, stop = 0x1001000, 0x1001100, 0x1001200, 0x101F000, 0x1000000
    def put(addr, value):
        u.mem_write(addr, struct.pack('<I', value & 0xffffffff))
    def call(name, arguments=()):
        u.mem_write(stack, struct.pack('<'+'I'*(len(arguments)+1), stop, *[v & 0xffffffff for v in arguments]))
        u.reg_write(UC_X86_REG_ESP, stack)
        u.reg_write(UC_X86_REG_ECX, obj)
        u.emu_start(ADDRESSES[name], stop, count=2000)
        if u.reg_read(UC_X86_REG_EIP) != stop:
            raise RuntimeError('Original routine exceeded instruction budget: '+name)
        return u.reg_read(UC_X86_REG_EAX)
    vectors, expected = [], []
    def case(op, desired, start, began, duration, rate, tick, value=0):
        u.mem_write(obj, struct.pack('<IIiiiI', desired, start, began, 0, duration, rate))
        put(ADDRESSES['frame_counter'], tick)
        put(arg, value)
        changed = 0
        if op == 'D': changed = call('set_desired', (arg,)) & 255
        elif op == 'S': changed = call('set_current', (arg,)) & 255
        elif op == 'R': call('set_rate', (value,))
        call('current', (result,))
        current = struct.unpack('<H', u.mem_read(result, 2))[0]
        flags = [call(n) & 255 for n in ('rotating','clockwise','counterclockwise')]
        state = struct.unpack('<IIiiiI', u.mem_read(obj, 24))
        expected.append([current, *flags, state[0]&65535, state[1]&65535, state[2], state[4], state[5]&65535, changed])
        vectors.append(' '.join(map(str, (op, desired, start, began, duration, rate, tick, value))))
    # Semantic boundary states: timer expiry/paused sentinel, short turns, 16-bit tie,
    # zero/signed rates, and the low-16 signed narrowing of the quotient.
    facings = [0,1,255,256,1279,1280,1281,8191,8192,8193,32767,32768,65535]
    for start in facings:
        for desired in facings:
            for rate in [0,1,256,1280,32512,32768,65535]:
                for tick in [0,1,5,6,7,30]:
                    case('C',desired,start,0,6,rate,tick)
    rng = random.Random(0x524132)
    for i in range(2500):
        desired, start, value = (rng.randrange(65536) for _ in range(3))
        rate = rng.choice([0,1,256,1280,1792,32512,32768,65535])
        began = rng.choice([-1,0,20,2147483640])
        tick = rng.choice([0,1,20,25,60,2147483647,-2147483648])
        duration = rng.choice([0,1,6,25,32768])
        op = rng.choice(['C','D','S','R'])
        if op == 'R': value = rng.choice([-257,-129,-128,-1,0,1,5,127,128,256,1000])
        case(op,desired,start,began,duration,rate,tick,value)
    # Live sequences: perform a request, advance, then interrupt without reinitializing
    # the logical state. Compare both state and derived heading after every operation.
    for _ in range(200):
        desired=start=rng.randrange(65536);began=duration=0;rate=rng.choice([256,1280,1792,32512])
        for tick in range(35):
            op = 'D' if tick in (0,4,12,25) else 'C'
            value = rng.randrange(65536) if op == 'D' else 0
            case(op,desired,start,began,duration,rate,tick,value)
            _,_,_,_,desired,start,began,duration,rate,_ = expected[-1]
    proc = subprocess.run([str(args.native_vectors)], input='\n'.join(vectors)+'\n', text=True, capture_output=True, check=True)
    actual = [[int(x) for x in line.split()] for line in proc.stdout.splitlines()]
    if len(actual) != len(expected):
        raise RuntimeError(f'Native result count {len(actual)} differs from {len(expected)}')
    for i,(a,e) in enumerate(zip(actual,expected)):
        if a != e:
            raise AssertionError(f'Case {i}: {vectors[i]}\noriginal={e}\nnative={a}')
    report = {'executable_sha256': digest, 'embedded_file_version': '1.08',
              'native_vectors_sha256': hashlib.sha256(args.native_vectors.read_bytes()).hexdigest(),
              'cases':len(expected), 'matched':len(expected), 'addresses':{k:hex(v) for k,v in ADDRESSES.items()},
              'scope':'Facing state, interpolation, requests, ROT; no locomotion, rendering or full-game timing claim',
              'seed':0x524132, 'original_code_patched':False, 'windows_apis_stubbed':False}
    args.report.parent.mkdir(parents=True,exist_ok=True)
    args.report.write_text(json.dumps(report,indent=2)+'\n')
    print(f'{len(expected):,} base RA2 original/native facing comparisons: PASS')
    print('No original instructions patched; no API stubs; executable hash pinned.')
if __name__ == '__main__':
    main()
