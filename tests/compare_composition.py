#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Compare bounded world projection and complete original buffer-surface composition."""
import argparse,hashlib,json,random,struct,subprocess
from pathlib import Path
from original_composition import TmpOracle,FlatDepthOracle
from compare_original import EXPECTED
p=argparse.ArgumentParser(description=__doc__);p.add_argument('--exe',type=Path,required=True);p.add_argument('--data-dir',type=Path,default=Path('private/game'));p.add_argument('--native',type=Path,default=Path('build/native/composition-vectors'));p.add_argument('--report',type=Path,default=Path('private/composition-report.json'));a=p.parse_args()
o=TmpOracle(a.exe);out=Path('private/composition/assets');subprocess.run([str(a.native),'--export',str(a.data_dir),str(out)],check=True)
rng=random.Random(0x524137);commands=[];expected=[];labels=[];groups={}
def case(command,result,label,group):
 commands.append(command);expected.append(list(map(str,result)));labels.append(label);groups[group]=groups.get(group,0)+1
for n in range(256):
 x,y=[rng.randrange(-100000,100001) for _ in range(2)];z=[0,104,416,624,727,728,729,1456,-104,-728][n%10]
 case(f'P {x} {y} {z}',o.projection(x,y,z),f'projection #{n}','world projection')
for heading in sorted({(i*8192+d)&65535 for i in range(8) for d in [-1,0,1,4095,4096]}):case(f'O {heading}',[o.order(heading)],f'order {heading}','part order')
foot=FlatDepthOracle(a.exe)
for height in [0,104,416,624,727,728,729,1456]:case(f'Z {height}',[foot.adjustment(height)],f'flat depth {height}','flat unit depth')
palette=[rng.randrange(65536) for _ in range(53*256)]
for n in range(96):
 w,h,sw,sh=64,48,19,17;box=[[-2,0,19,15],[2,1,16,13],[0,0,19,17]][n%3];at=[[-10,-2],[-1,0],[0,-10],[8,8],[55,39],[80,70]][n%6];clip=[0,0,w,h] if n%2 else [4,3,55,39]
 z=[-1,-61,-106,0,-7][n%5];brightness=[1000,0,500,2000,1250][n%5]
 source=[rng.randrange(1,256) if i%7 else 0 for i in range(sw*sh)];colors=[rng.randrange(65536) for _ in range(w*h)]
 depth=[rng.choice([0,65535,32768-(i//w)+z-20+rng.randrange(41)]) for i in range(w*h)];alpha=[rng.randrange(256) for _ in range(w*h)]
 color,zplane=o.blit(w,h,source,sw,sh,box,at,clip,z,brightness,colors,depth,alpha,palette)
 def digest(values):return hashlib.sha256(struct.pack('<'+'H'*len(values),*values)).hexdigest()
 case('B '+' '.join(map(str,[w,h,sw,sh,*box,*at,*clip,z,brightness,*source,*colors,*depth,*alpha,*palette])),[digest(color),digest(zplane)],f'unit blit #{n}','complete unit surfaces')
for name in ['clear01.tem','cliff01.tem','slope01.tem']:
 blob=(out/name).read_bytes();cols,rows=struct.unpack_from('<II',blob)
 for sub in range(cols*rows):
  if not struct.unpack_from('<I',blob,16+4*sub)[0]:continue
  for x,y,level in [(15,22,0),(15,22,4),(40,-3,2),(-4,10,7)]:
   color,zplane=o.tmp(blob,x,y,level,sub)
   case(f'T {out/name} {sub} {x} {y} {level}',[digest(color),digest(zplane)],f'tile {name}/{sub} {x}/{y}/{level}','complete TMP surfaces')
Path('private/composition/vectors.txt').write_text('\n'.join(commands)+'\n');Path('private/composition/expected.json').write_text(json.dumps({'commands':commands,'expected':expected,'labels':labels}))
p=subprocess.run([str(a.native)],input='\n'.join(commands)+'\n',text=True,capture_output=True,check=True);actual=[line.split() for line in p.stdout.splitlines()]
assert len(actual)==len(expected)
for label,x,y in zip(labels,actual,expected):
 if x!=y:raise AssertionError(f'{label}\n native={x}\n original={y}')
report={'executable_sha256':EXPECTED,'native_sha256':hashlib.sha256(a.native.read_bytes()).hexdigest(),'groups':groups,'matched_cases':len(expected),'assets_sha256':{p.name:hashlib.sha256(p.read_bytes()).hexdigest() for p in out.iterdir()},'original_instructions_modified':False,'scope':'Original world projection; normal barrel/turret order block; complete flat ZRead/Alpha unit blit on real BSurface methods; ordinary TMP draws with supplied file getter, palette and alpha. No whole-game, lighting-source, cache or shadow parity.'}
a.report.write_text(json.dumps(report,indent=2)+'\n');print(f'{len(expected)} original/native world/composition cases: PASS');print(groups)
