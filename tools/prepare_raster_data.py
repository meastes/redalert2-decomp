#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Prepare owned raster traversal and trigonometry data; no original code execution."""
import argparse,hashlib,struct
from pathlib import Path
from prepare_direction_data import EXPECTED

def extract(data):
    if hashlib.sha256(data).hexdigest()!=EXPECTED:raise ValueError('Unsupported executable hash')
    pe=struct.unpack_from('<I',data,0x3c)[0];count=struct.unpack_from('<H',data,pe+6)[0];optional=struct.unpack_from('<H',data,pe+20)[0]
    def at(va,size):
        rva=va-0x400000
        for i in range(count):
            p=pe+24+optional+40*i;start,length,offset=struct.unpack_from('<III',data,p+12)
            if start<=rva and rva-start+size<=length:return data[offset+rva-start:offset+rva-start+size]
        raise ValueError('Raster data outside PE section')
    return b'RA2RST1\0'+bytes.fromhex(EXPECTED)+at(0x7e36b0,8*36)+at(0x7ea0e4,10240*4)+at(0x7c3128,8)+at(0x788090,8)+at(0x7998c0,8)
def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('--exe',type=Path,required=True);p.add_argument('--output',type=Path,default=Path('private/derived/raster-data.bin'));a=p.parse_args()
    source=a.exe.resolve();output=a.output.resolve()
    if output==source or output.is_relative_to(source.parent):raise SystemExit('Use output outside the source installation')
    blob=extract(source.read_bytes())
    if output.exists() and output.read_bytes()!=blob:raise SystemExit('Refusing to overwrite different derived data')
    output.parent.mkdir(parents=True,exist_ok=True)
    if not output.exists():output.write_bytes(blob)
    print(f'Prepared {len(blob)} bytes: {output}\nSHA-256: '+hashlib.sha256(blob).hexdigest())
if __name__=='__main__':main()
