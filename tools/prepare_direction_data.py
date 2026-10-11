#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Prepare owned angle data outside Git; never modify the supplied executable/install.
The native runtime continues to read only track data from GAME.EXE.
"""
import argparse
import hashlib
import struct
from pathlib import Path

EXPECTED='135a57a026aebd62d80ed71a896ad9b5ab56ada781cdf80be99727849db64743'
MAGIC=b'RA2DIR1\0'
def extract(data):
    if hashlib.sha256(data).hexdigest()!=EXPECTED:
        raise ValueError('Unsupported executable hash; recover this build before extracting tables')
    pe=struct.unpack_from('<I',data,0x3c)[0]
    count=struct.unpack_from('<H',data,pe+6)[0]
    optional=struct.unpack_from('<H',data,pe+20)[0]
    def at(va,size):
        rva=va-0x400000
        for i in range(count):
            p=pe+24+optional+40*i
            start,raw_size,offset=struct.unpack_from('<III',data,p+12)
            if start<=rva and rva-start+size<=raw_size:
                result=data[offset+rva-start:offset+rva-start+size]
                if len(result)!=size:raise ValueError('Truncated PE range')
                return result
        raise ValueError('Table outside supplied PE sections')
    return (MAGIC+bytes.fromhex(EXPECTED)+at(0x7fc114,4097*4)+
            at(0x800118,4)+at(0x78bf94,4)+at(0x78bf98,4)+
            at(0x788158,8)+at(0x786630,8)+at(0x786628,8))

def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--exe',type=Path,required=True)
    parser.add_argument('--output',type=Path,default=Path('private/derived/direction-data.bin'))
    args=parser.parse_args()
    output=args.output.resolve();source=args.exe.resolve()
    if output==source or output.is_relative_to(source.parent):
        raise SystemExit('Use a separate private output directory, outside the source installation')
    blob=extract(source.read_bytes())
    if output.exists() and output.read_bytes()!=blob:
        raise SystemExit('Refusing to overwrite different derived data; choose a fresh private output path')
    output.parent.mkdir(parents=True,exist_ok=True)
    if not output.exists():output.write_bytes(blob)
    print(f'Prepared {len(blob)} bytes: {output}')
    print('Derived data SHA-256: '+hashlib.sha256(blob).hexdigest())
if __name__=='__main__':main()
