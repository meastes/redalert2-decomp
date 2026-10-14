#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Compare actual Unit/Drive shadow keys, full Foot forwarding and selected masks."""
import argparse,hashlib,json,random,struct,subprocess
from pathlib import Path
from compare_original import EXPECTED
def digest(p):return hashlib.sha256(Path(p).read_bytes()).hexdigest()
p=argparse.ArgumentParser(description=__doc__)
p.add_argument('--exe',type=Path,required=True);p.add_argument('--native',type=Path,default=Path('build/native/shadow-key-vectors'))
p.add_argument('--data-dir',type=Path,default=Path('private/game'));p.add_argument('--expectations',type=Path)
p.add_argument('--raster-data',type=Path,default=Path('private/derived/raster-data.bin'));p.add_argument('--render-data',type=Path,default=Path('private/derived/render-data.bin'))
p.add_argument('--report',type=Path,default=Path('private/shadow-key-report.json'))
a=p.parse_args();work=Path('private/shadow-keys');work.mkdir(parents=True,exist_ok=True)
if digest(a.exe)!=EXPECTED:raise ValueError('Unsupported executable hash')
if a.expectations:
 saved=json.loads(a.expectations.read_text());commands=saved['commands'];expected=saved['expected'];report=saved['report']
 if report['executable_sha256']!=EXPECTED or report['raster_data_sha256']!=digest(a.raster_data) or report['render_data_sha256']!=digest(a.render_data):raise ValueError('Cached identity mismatch')
 for path,h in report['input_sha256'].items():
  if digest(path)!=h:raise ValueError('Cached input mismatch: '+path)
else:
 from original_shadow_keys import ShadowKeysOracle
 o=ShadowKeysOracle(a.exe);commands=[];expected=[];groups={};rng=random.Random(0x52413134)
 def add(group,command,result):
  commands.append(' '.join(map(str,command)));expected.append(list(map(str,result)));groups[group]=groups.get(group,0)+1
 bodies=[-2147483648,-1,0,1,31,32,992,1023,1024,32768,2147483647]
 headings=[0,1023,1024,2048,8192,32767,32768,64511,64512,65535]
 for body in bodies:
  for heading in headings:
   for y in [-2147483648,-17,-16,-1,0,15,16,31,2147483647]:
    speed=rng.choice([-1,0,1,1,2,3,4,5]);balloon=rng.choice([False,False,True])
    add('unit_seed_flat_drive',['K',body,heading,y,speed,int(balloon)],o.keys(body,heading,y,speed,balloon))
 for i in range(512):
  body=rng.randrange(-2147483648,2147483648);heading=rng.randrange(65536);y=rng.randrange(-2147483648,2147483648)
  speed=rng.choice([-1,0,1,2,3,4,5,7]);balloon=rng.choice([False,False,True])
  add('unit_seed_flat_drive',['K',body,heading,y,speed,int(balloon)],o.keys(body,heading,y,speed,balloon))
 for current in [-2147483648,-2,-1,0,1,2,3,4,5,6,7,2147483647]:
  for crusher in [False,True]:add('unit_speed_default',['D',current,int(crusher)],o.speed_default(current,crusher))
 # Execute the real flat Drive predicate/point too, supplying only actor height zero.
 for at in [[0,0],[123,-234],[2147483647,-2147483648],[-2147483648,2147483647]]:
  add('complete_foot_real_flat_drive',['G',*at],o.foot(at,[0,0],True,1,True))
 # General complete Foot cases supply virtual results and record full forwarding.
 for has in [False,True]:
  for predicate in [0,1,2,255]:
   for loc,offset in [([0,0],[0,0]),([10,-10],[-3,4]),([2147483647,-2147483648],[1,-1]),([-2147483648,2147483647],[-1,1])]:
    add('complete_foot_forwarding',['F',*loc,*offset,int(has),predicate],o.foot(loc,offset,has,predicate))
 for i in range(512):
  loc=[rng.randrange(-2147483648,2147483648) for _ in range(2)];offset=[rng.randrange(-2147483648,2147483648) for _ in range(2)]
  has=rng.choice([True,True,False]);predicate=rng.choice([0,1,1,2,255])
  add('complete_foot_forwarding',['F',*loc,*offset,int(has),predicate],o.foot(loc,offset,has,predicate))
 assets=Path('private/staging/assets');subprocess.run(['build/native/staging-vectors','--export',str(a.data_dir),str(assets)],check=True)
 model=o.load(assets/'htnk.vxl');o.begin_cache();add('protocol_reset',['O'],['reset']);snapshots={}
 angle=struct.unpack('<f',o.u.mem_read(0x785cf0,4))[0];offset=struct.unpack('<3f',struct.pack('<3I',*o.offset(angle)))
 for n in range(129):
  heading=((n%32) if n<64 else (31-n%32))*2048 if n<128 else 0
  body=((((heading>>10)+1)>>1)&31)<<5;words=o.keys(body,heading);key=words[0]
  pose=struct.unpack('<12f',struct.pack('<12I',*words[1:]));camera=o.matrices(heading,heading)[0][2];style=n%3
  candidate,meta=o.shadow(model,pose,camera,offset,style,0,0)
  events=o.dispatch(key,0,False,False,True,False,True);built=events[0][0]=='render'
  identity=events[1][1] if built else events[0][1]
  if built:snapshots[identity]=(candidate,meta[:6])
  pixels,rectangle=snapshots[identity]
  add('selected_owned_shadow_masks',['R',assets,body,heading,style],[key,int(built),hashlib.sha256(pixels).hexdigest(),*rectangle])
 inputs=[assets/'htnk.vxl',*[Path('tests')/name for name in ['compare_shadow_keys.py','original_shadow_keys.py','original_staging.py','original_shadow_color.py','original_composition.py','original_raster.py','original_presentation.py']]]
 report={'executable_sha256':EXPECTED,'raster_data_sha256':digest(a.raster_data),'render_data_sha256':digest(a.render_data),'input_sha256':{str(path):digest(path) for path in inputs},'groups':groups,'seed':0x52413134,'original_instructions_modified':False,'scope':'Actual ordinary Unit seed blocks and complete flat Drive Shadow_Matrix/base pose with supplied point and map cell. Complete Foot dispatch with virtual predicate/point and final-wrapper recorder; all other forwarded arguments asserted unchanged. Selected original occupied-column masks/crops plus original successful shadow-wrapper decisions use logical snapshot identities. Full Unit draw, original compressed pool/lifecycle, nonflat/status/airborne profiles excluded.'}
 (work/'expected.json').write_text(json.dumps({'commands':commands,'expected':expected,'report':report})+'\n')
r=subprocess.run([str(a.native),str(a.raster_data),str(a.render_data)],input='\n'.join(commands)+'\n',text=True,capture_output=True)
if r.returncode:raise RuntimeError(r.stderr)
actual=[line.split() for line in r.stdout.splitlines()]
if len(actual)!=len(expected):raise AssertionError('Result count mismatch')
for i,(x,y) in enumerate(zip(actual,expected)):
 if x!=y:raise AssertionError(f'{i} {commands[i]}: native {x}, original {y}')
report={**report,'native_sha256':digest(a.native),'cases':len(commands)}
if a.expectations:report['cached_expectations_sha256']=digest(a.expectations)
a.report.parent.mkdir(parents=True,exist_ok=True);a.report.write_text(json.dumps(report,indent=2)+'\n')
print(f'{len(commands):,} original/native shadow-key protocol results: PASS; {report["groups"]}')
