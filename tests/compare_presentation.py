#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Compare recovered lighting, RGB565 palette, VPL lookup and depth primitives."""
import argparse
import hashlib
import json
import math
import random
import struct
import subprocess
from collections import Counter
from pathlib import Path
from original_presentation import PresentationOracle
from compare_original import EXPECTED

p=argparse.ArgumentParser(description=__doc__)
p.add_argument('--exe',type=Path,required=True)
p.add_argument('--vpl',type=Path,help='Existing private VPL; otherwise export it read-only from --data-dir')
p.add_argument('--data-dir',type=Path,default=Path('private/game'))
p.add_argument('--render-data',type=Path,default=Path('private/derived/render-data.bin'))
p.add_argument('--native',type=Path,default=Path('build/native/presentation-vectors'))
p.add_argument('--report',type=Path,default=Path('private/presentation-report.json'))
a=p.parse_args();o=PresentationOracle(a.exe);rng=random.Random(0x524135)
if a.vpl is None:
    a.vpl=Path('private/presentation/voxels.vpl')
    subprocess.run([str(a.native),'--export-vpl',str(a.data_dir),str(a.vpl)],check=True)
commands=[];expected=[];labels=[];groups=Counter()
def case(command,value,group):
    commands.append(command);expected.append(value);labels.append(group+f' #{len(commands)}');groups[group]+=len(value)
def f32(v):return struct.unpack('<f',struct.pack('<f',v))[0]
def vector():
    v=[rng.uniform(-1,1) for _ in range(3)];n=math.sqrt(sum(x*x for x in v));return [f32(x/n) for x in v]
for kind in range(1,5):
    for n in range(48):
        light,view=vector(),vector();intensity=[1.,2.,3.,8.][n%4];single=n%3==0
        if n<6:light=[[0,0,0],[0,0,1],[1,0,0],[-1,0,0],[0,1,0],[0,-1,0]][n];view=[0,0,1]
        if n==6:light=[0,0,-1];view=[0,0,1]
        case('L '+' '.join(map(str,[kind,int(single),*light,*view,intensity])),o.lighting(kind,light,view,intensity,single),'normal shades')
for n in range(24):
    shades=1 if n%4==0 else 53
    tint=[[1000]*3,[0]*3,[2000]*3,[-100,999,3000],[500,1500,750],[1001,998,1000]][n%6]
    palette=[rng.randrange(256) for _ in range(768)];mask=[int(n%3==0 or (n%3==1 and 16<=i<=31)) for i in range(256)]
    case('P '+' '.join(map(str,[shades,*tint,*palette,*mask])),o.palette(shades,tint,palette,mask),'RGB565 palette entries')
vpl=a.vpl.read_bytes();sections=struct.unpack_from('<I',vpl,8)[0]
for shade in range(sections):
    for color in range(256):case(f'V {color} {shade}',o.vpl(vpl,color,shade),'VPL lookups')
for n in range(160):
    candidate=[-1,0,1,32767,65534,65535,65536,100][n%8];size=1+n%31;start=n%size;count=n%97
    palette=[rng.randrange(65536) for _ in range(256)];source=[rng.randrange(256) if i%7 else 0 for i in range(count)]
    destination=[rng.randrange(65536) for _ in range(count)]
    depth=[(candidate+[-1,0,1,32000][i%4])&65535 for i in range(size)]
    case('Z '+' '.join(map(str,[candidate,count,size,start,*palette,*source,*destination,*depth])),o.span(candidate,palette,source,destination,depth,start),'depth outputs')
out=Path('private/presentation');out.mkdir(parents=True,exist_ok=True)
(out/'vectors.txt').write_text('\n'.join(commands)+'\n');(out/'expected.json').write_text(json.dumps({'commands':commands,'expected':expected,'labels':labels}))
proc=subprocess.run([str(a.native),str(a.render_data),str(a.vpl)],input='\n'.join(commands)+'\n',text=True,capture_output=True,check=True)
actual=[[int(v) for v in line.split()] for line in proc.stdout.splitlines()]
if len(actual)!=len(expected):raise AssertionError('Output count mismatch')
for label,x,y in zip(labels,actual,expected):
    if x!=y:
        differences=[(i,xx,yy) for i,(xx,yy) in enumerate(zip(x,y)) if xx!=yy]
        raise AssertionError(f'{label}: lengths {len(x)}/{len(y)}, differences (index,native,original): {differences[:12]}')
report={'executable_sha256':EXPECTED,'native_sha256':hashlib.sha256(a.native.read_bytes()).hexdigest(),'vpl_sha256':hashlib.sha256(vpl).hexdigest(),'render_data_sha256':hashlib.sha256(a.render_data.read_bytes()).hexdigest(),'cases':len(expected),'matched_values':sum(groups.values()),'groups':dict(groups),'seed':0x524135,'x87_control_word':'0x0e7f','original_instruction_bytes_changed':False,'fixture_services':[], 'scope':'Full normal shade kernels, LightConvert scalar RGB565 output with supplied palette/mask/tint, VPL lookup block, transparent depth span including circular buffer wrap. No original full-frame or rasterizer parity.'}
a.report.parent.mkdir(parents=True,exist_ok=True);a.report.write_text(json.dumps(report,indent=2)+'\n')
print(f'{len(expected):,} presentation cases / {sum(groups.values()):,} original/native values: PASS');print(dict(groups))
