#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Owned static TREE01 guards and read-only export boundaries; native integration."""
import argparse,subprocess,tempfile
from pathlib import Path
p=argparse.ArgumentParser(description=__doc__);p.add_argument('--data-dir',type=Path,required=True)
p.add_argument('--native',type=Path,default=Path('build/native/redalert2-native'));a=p.parse_args()
source=a.data_dir.resolve();build=Path('build').resolve()
if build==source or source in build.parents:raise ValueError('Fixtures must be outside source installation')
with tempfile.TemporaryDirectory(prefix='scenery-assets-',dir=build) as work:
 work=Path(work);export=work/'export';fixture=work/'game';fixture.mkdir();checks=0
 exporter='build/native/scenery-vectors'
 subprocess.run([exporter,'--export',str(source),str(export)],check=True)
 for path in source.iterdir():
  if path.is_file() and path.name.lower() not in ('mp03t4.map','rules.ini','art.ini','tree01.tem'):(fixture/path.name).symlink_to(path)
 originals={name:(export/name).read_bytes() for name in ('mp03t4.map','rules.ini','art.ini','tree01.tem')}
 def run(name,changes={},error=None):
  global checks
  for file,data in originals.items():(fixture/file).write_bytes(changes.get(file,data))
  target=work/(name+'.ppm')
  r=subprocess.run([str(a.native),'--data-dir',str(fixture),'--render',str(target)],capture_output=True,text=True)
  if error:assert r.returncode and error in r.stderr and not target.exists(),(name,r.stderr)
  else:assert r.returncode==0,(name,r.stderr)
  checks+=1
 run('stock')
 run('unverified-theater',{'mp03t4.map':originals['mp03t4.map'].replace(b'Theater=TEMPERATE',b'Theater=SNOW')},'Only TEMPERATE maps are currently verified')
 run('strength-sentinel',{'rules.ini':originals['rules.ini']+b'\n[TREE01]\nStrength=-1\n'})
 for tree in ('TREE05','TREE13','TREE28'):
  run(tree+'-animated',{'rules.ini':originals['rules.ini']+f'\n[{tree}]\nIsAnimated=yes\n'.encode()},'Only stock static ordinary tree types')
 for key in ('IsAnimated','SpawnsTiberium','IsVeinhole','WaterBound'):
  run(key,{'rules.ini':originals['rules.ini']+f'\n[TREE01]\n{key}=yes\n'.encode()},'Only stock static ordinary tree types')
 run('strength',{'rules.ini':originals['rules.ini']+b'\n[TREE01]\nStrength=1\n'},'Only stock static ordinary tree types')
 run('image',{'rules.ini':originals['rules.ini']+b'\n[TREE01]\nImage=TREE02\n'},'Only stock static ordinary tree types')
 for key,value in [('Theater','no'),('Foundation','2x2'),('Image','TREE02')]:
  run(key,{'art.ini':originals['art.ini']+f'\n[TREE01]\n{key}={value}\n'.encode()},'Only stock static ordinary tree types')
 run('map-override',{'mp03t4.map':originals['mp03t4.map']+b'\n[TREE01]\nName=Override\n'},'Only stock static ordinary tree types')
 bad=bytearray(originals['tree01.tem']);bad[16]=2
 run('format',{'tree01.tem':bad},'Only format-3 SHP')
 run('truncated',{'tree01.tem':originals['tree01.tem'][:-16]},'Truncated or invalid')
 # Export failures must leave the fixture contents untouched. Never target the
 # actual source installation, even for tests of the rejection path.
 def rejected(src,out):
  global checks
  r=subprocess.run([exporter,'--export',str(src),str(out)],capture_output=True,text=True)
  assert r.returncode,(src,out);checks+=1
 rejected(fixture,fixture/'export')
 link=work/'linked-export';link.symlink_to(export,target_is_directory=True);rejected(source,link)
 child=work/'exports';child.mkdir();(child/'tree01.tem').symlink_to(export/'tree01.tem');rejected(source,child)
 (export/'tree01.tem').write_bytes(b'different');rejected(source,export)
 assert (export/'tree01.tem').read_bytes()==b'different'
print(f'{checks} owned-data scenery/profile/export checks: PASS (native integration only)')
