#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Compare original actor keys, complete healthy lit cache wrapper and selected buffers."""
import argparse,hashlib,json,random,subprocess
from pathlib import Path
from compare_original import EXPECTED
def digest(p):return hashlib.sha256(Path(p).read_bytes()).hexdigest()
p=argparse.ArgumentParser(description=__doc__)
p.add_argument('--exe',type=Path,required=True);p.add_argument('--native',type=Path,default=Path('build/native/voxel-cache-vectors'))
p.add_argument('--data-dir',type=Path,default=Path('private/game'))
p.add_argument('--raster-data',type=Path,default=Path('private/derived/raster-data.bin'));p.add_argument('--render-data',type=Path,default=Path('private/derived/render-data.bin'))
p.add_argument('--report',type=Path,default=Path('private/voxel-cache-report.json'));p.add_argument('--expectations',type=Path)
a=p.parse_args();work=Path('private/voxel-cache');work.mkdir(parents=True,exist_ok=True)
if digest(a.exe)!=EXPECTED:raise ValueError('Unsupported executable hash')
if a.expectations:
 saved=json.loads(a.expectations.read_text());commands=saved['commands'];expected=saved['expected'];report=saved['report']
 if report['executable_sha256']!=EXPECTED or report['raster_data_sha256']!=digest(a.raster_data) or report['render_data_sha256']!=digest(a.render_data):raise ValueError('Cached identity mismatch')
 for f,h in report['input_sha256'].items():
  if digest(f)!=h:raise ValueError('Cached input mismatch: '+f)
else:
 from original_voxel_cache import VoxelCacheOracle
 o=VoxelCacheOracle(a.exe);rng=random.Random(0x52413133);commands=[];expected=[];groups={}
 def add(group,command,result):
  commands.append(' '.join(map(str,command)));expected.append(list(map(str,result)));groups[group]=groups.get(group,0)+1
 def reset():
  o.begin();add('protocol_resets',['O'],['reset'])
 angles=[0,1,1023,1024,2047,2048,8191,8192,32767,32768,64511,64512,65535]
 for loco in [-2147483648,-2,-1,0,1,31,32,1023,65535,2147483647]:
  for frame in [-1,0,1,31,32,63,2147483647]:
   for heading in angles:
    offset=rng.choice([0,0,1,-1,128]);add('actor_key_blocks',['K',loco,frame,heading,offset],o.keys(loco,frame,heading,offset))
 for i in range(1024):
  loco=rng.randrange(-2147483648,2147483648);frame=rng.randrange(-2147483648,2147483648);heading=rng.randrange(65536);offset=rng.choice([0,1,64,-64])
  add('actor_key_blocks',['K',loco,frame,heading,offset],o.keys(loco,frame,heading,offset))
 for sequence in range(12):
  reset();keys=[0,31,-1,-2,2147483647,-2147483648]+rng.sample(range(-2000,2001),64)
  rows=[(k,True,False,True) for k in keys]
  rows += [(k,True,False,True) for k in keys[::-1]]
  rows += [(rng.choice(keys),rng.choice([True,True,False]),rng.choice([False,False,True]),rng.choice([True,True,False])) for _ in range(64)]
  rows += [(0,True,False,False),(999999,True,False,False),(-1,True,False,False)]
  for key,available,disabled,valid in rows:
   frame=rng.randrange(64);brightness=rng.randrange(2201)
   result=o.dispatch(key,available,disabled,valid,frame,brightness)
   add('healthy_lit_wrapper_index',['D',key,int(available),int(disabled),int(valid),frame,brightness],[v for row in result for v in row])
 # Reuse the staging helper's source-path/symlink/different-content safeguards.
 # The harness never downloads or modifies the supplied installation.
 assets=Path('private/staging/assets');subprocess.run(['build/native/staging-vectors','--export',str(a.data_dir),str(assets)],check=True)
 names=['htnk','htnktur','htnkbarl'];vpl=(assets/'voxels.vpl').read_bytes()
 models=[o.load(assets/(n+'.vxl')) for n in names]
 # Each part has a separate supplied type index, as in the actual Unit caller.
 reset();frames={}
 for bh,th in [(0,0)]+[(b*2048,0) for b in range(32)]+[(b*2048,8192) for b in range(32)]+[(0,t*2048) for t in range(32)]+[(0,0),(32768,0),(0,0)]:
  matrices,_,loco=o.matrices(bh,th);body,turret,camera=matrices;body_key,turret_key=o.keys(loco,0,th,0)
  for part in range(3):
   o.index=0x1604000+part*0x40
   key=turret_key if part else body_key
   matrix=o.multiply(camera,turret if part else body);candidate,meta=o.draw(models[part],matrix,vpl,o.shades(models[part],matrix))
   events=o.dispatch(key,True,False,True)
   built=events[0][0]=='render';identity=events[1][1] if built else events[0][1]
   if built:frames[identity]=(candidate,meta[:6])
   selected,rectangle=frames[identity]
   add('selected_owned_cached_buffers',['R',assets,part,bh,th,0],[key,int(built),0,hashlib.sha256(selected).hexdigest(),*rectangle])
 # Explicit bypass still renders after warm hits and does not replace cached images.
 for bh,th in [(0,0),(32768,0),(0,8192),(0,0)]:
  matrices,_,loco=o.matrices(bh,th);body,turret,camera=matrices;body_key,turret_key=o.keys(loco,0,th,0)
  for part in range(3):
   o.index=0x1604000+part*0x40;key=turret_key if part else body_key
   matrix=o.multiply(camera,turret if part else body);candidate,meta=o.draw(models[part],matrix,vpl,o.shades(models[part],matrix))
   events=o.dispatch(key,True,True,True);assert len(events)==2 and events[0][0]=='render'
   add('owned_bypass_buffers',['R',assets,part,bh,th,1],[key,1,1,hashlib.sha256(candidate).hexdigest(),*meta[:6]])
 inputs=[*assets.iterdir(),*[Path('tests')/n for n in ['compare_voxel_cache.py','original_voxel_cache.py','original_staging.py','original_shadow_color.py','original_composition.py','original_raster.py','original_presentation.py']]]
 report={'executable_sha256':EXPECTED,'raster_data_sha256':digest(a.raster_data),'render_data_sha256':digest(a.render_data),'input_sha256':{str(f):digest(f) for f in inputs if f.is_file()},'groups':groups,'seed':0x52413133,'services':o.services,'heap_file_services':o.counts,'original_instructions_modified':False,'scope':'Actual Unit body/turret key blocks, complete healthy ordinary lit wrapper, real signed comparator/qsort/search and successful index growth. Virtual healthy predicates/type/house query, render rectangle, snapshot identity and cached draw are fixtures. Owned selected buffers combine original pose/lighting/raster with wrapper decisions and logical snapshot contents. Full actor/type creation, compressed pool/failure/eviction, status flags, shadow identity and whole-frame parity excluded.'}
 (work/'expected.json').write_text(json.dumps({'commands':commands,'expected':expected,'report':report})+'\n')
result=subprocess.run([str(a.native),str(a.raster_data),str(a.render_data)],input='\n'.join(commands)+'\n',text=True,capture_output=True)
if result.returncode:raise RuntimeError(result.stderr)
actual=[row.split() for row in result.stdout.splitlines()]
if len(actual)!=len(expected):raise AssertionError(f'Result count {len(actual)}/{len(expected)}')
for i,(x,y) in enumerate(zip(actual,expected)):
 if x!=y:raise AssertionError(f'{i} {commands[i][:180]}: native {x[:12]}, original {y[:12]}')
report={**report,'native_sha256':digest(a.native),'cases':len(commands)}
if a.expectations:report['cached_expectations_sha256']=digest(a.expectations)
a.report.parent.mkdir(parents=True,exist_ok=True);a.report.write_text(json.dumps(report,indent=2)+'\n')
print(f'{len(commands):,} original/native voxel-cache protocol results: PASS; {report["groups"]}')
