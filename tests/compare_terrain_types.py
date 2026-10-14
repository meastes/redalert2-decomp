#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Compare base Terrain type/image decisions and every stock ordinary tree image."""
import argparse,hashlib,json,random,struct,subprocess
from pathlib import Path
from compare_original import EXPECTED

def digest(p):return hashlib.sha256(Path(p).read_bytes()).hexdigest()
def wordhash(v):return hashlib.sha256(struct.pack('<'+str(len(v))+'H',*v)).hexdigest()
p=argparse.ArgumentParser(description=__doc__);p.add_argument('--exe',type=Path,required=True)
p.add_argument('--native',type=Path,default=Path('build/native/scenery-vectors'));p.add_argument('--data-dir',type=Path,default=Path('private/game'))
p.add_argument('--expectations',type=Path);p.add_argument('--render-data',type=Path,default=Path('private/derived/render-data.bin'))
p.add_argument('--report',type=Path,default=Path('private/terrain-types-report.json'));a=p.parse_args()
if digest(a.exe)!=EXPECTED:raise ValueError('Unsupported executable hash')
work=Path('private/terrain-types');work.mkdir(parents=True,exist_ok=True)
if a.expectations:
 saved=json.loads(a.expectations.read_text());commands=saved['commands'];expected=saved['expected'];report=saved['report']
 if report['executable_sha256']!=EXPECTED or report['render_data_sha256']!=digest(a.render_data):raise ValueError('Cached identity mismatch')
 for path,h in report['input_sha256'].items():
  if digest(path)!=h:raise ValueError('Cached input mismatch: '+path)
else:
 from original_terrain_types import TerrainTypeOracle
 from original_scenery import SceneryOracle
 assets=work/'assets';subprocess.run([str(a.native),'--export',str(a.data_dir),str(assets)],check=True)
 o=TerrainTypeOracle(a.exe);commands=[];expected=[];groups={};rng=random.Random(0x52413136)
 def add(group,command,result):
  commands.append(' '.join(map(str,command)));expected.append(list(map(str,result)));groups[group]=groups.get(group,0)+1
 for current in [-2147483648,-200,-2,-1,0,1,2,200,2147483647]:
  for stock in [-2147483648,-1,0,1,2,200,32767,2147483647]:add('strength_default_prefix',['S',current,stock],o.strength(current,stock))
 for n in range(384):
  force=n%2;requested=n//2%3;previous=[-1,0,1,2,3][n//6%5]
  count=n%9;items=[]
  for i in range(count):
   name=f'TREE{(n+i)%28+1:02}' if n%3 else f'tree{(n+i)%28+1:02}'
   items.append((name,rng.randrange(2),rng.randrange(2),rng.choice([0,0xffffffff,7,0x2000000+i*16]),rng.choice([0,0x2200000+i*16])))
  add('complete_theater_reload',['R',force,requested,previous,count,*[v for item in items for v in item]],o.reload(force,requested,previous,items))
 pal=[x<<2 for x in (assets/'temperat.pal').read_bytes()];iso=[x<<2 for x in (assets/'isotem.pal').read_bytes()]
 s=SceneryOracle(a.exe,pal);cvt,palette=s.converter(iso,pal,[992,992,832],53)
 paths=[assets/f'tree{n:02}.tem' for n in range(1,29)]
 for path in paths:
  blob=path.read_bytes();cw,ch=struct.unpack_from('<2H',blob,2)
  assert struct.unpack_from('<H',blob,6)[0]==2
  # A separate complete original Terrain call for each owned type at eight
  # placements: visible, clipped on each edge, alternate origin and fully outside.
  for n in range(8):
   w,h=160,128;loc=[[80,64],[0,64],[160,64],[80,0],[80,128],[15,23],[500,500],[110,80]][n]
   clip=[0,0,w,h] if n%3 else [7,9,140,108];height=[0,104,416,728][n%4]
   light=[0,500,1000,1312,2000,32767,-1,-32768][n];hp=-s.projection(0,0,height)[1]
   colors=[0x6bef]*(w*h);depth=[rng.choice([65535,32660,32768]) for _ in range(w*h)];alpha=[127]*(w*h)
   result=s.scene(blob,w,h,loc,clip,height,light,colors,depth,alpha,palette)
   add('owned_trees_complete_terrain_draws',['F',path,w,h,0,*loc,*clip,0,hp,0,light,*colors,*depth,*alpha,*palette],[wordhash(v) for v in result])
   for frame in range(2):
    z=-hp-(3 if frame else 12);flags=0x4e01 if frame else 0x4e00;gradient=0 if frame else 2
    result=s.draw(blob,frame,w,h,loc,clip,flags,z,gradient,light,colors,depth,alpha,palette,cvt)
    add('owned_trees_original_converter_draws',['I',path,w,h,frame,*loc,*clip,flags,z,gradient,light,*colors,*depth,*alpha,assets/'isotem.pal',992,992,832,53],[wordhash(v) for v in result])
 inputs=[*paths,assets/'isotem.pal',assets/'temperat.pal',*[Path('tests')/name for name in ['compare_terrain_types.py','original_terrain_types.py','original_scenery.py','original_unit_light.py','original_staging.py','original_shadow_color.py','original_composition.py','original_raster.py','original_presentation.py']]]
 report={'executable_sha256':EXPECTED,'render_data_sha256':digest(a.render_data),'input_sha256':{str(path):digest(path) for path in inputs},'groups':groups,'seed':0x52413136,'original_instructions_modified':False,'scope':'Terrain strength-default prefix with successful base ObjectType INI fixture; complete theater reload and _makepath with image/free services, ordered type writes and preserved arenas; complete original Terrain/SHP draws for all 28 owned ordinary tree images. Original INI parsing, file/cache ownership lifetime, actors/occupation/ordering and whole-frame parity excluded.'}
 (work/'expected.json').write_text(json.dumps({'commands':commands,'expected':expected,'report':report})+'\n')
r=subprocess.run([str(a.native),str(a.render_data)],input='\n'.join(commands)+'\n',capture_output=True,text=True)
if r.returncode:raise RuntimeError(r.stderr)
actual=[line.split() for line in r.stdout.splitlines()]
if len(actual)!=len(expected):raise AssertionError(f'Result count mismatch {len(actual)} != {len(expected)}')
for i,(x,y) in enumerate(zip(actual,expected)):
 if x!=y:raise AssertionError(f'case {i} {commands[i][:180]}: native {x}, original {y}')
report={**report,'native_sha256':digest(a.native),'cases':len(commands)}
if a.expectations:report['cached_expectations_sha256']=digest(a.expectations)
a.report.parent.mkdir(parents=True,exist_ok=True);a.report.write_text(json.dumps(report,indent=2)+'\n')
print(f'{len(commands):,} original/native terrain-type results: PASS; {report["groups"]}')
