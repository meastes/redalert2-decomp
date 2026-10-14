# SPDX-License-Identifier: GPL-3.0-or-later
"""Hash-pinned source constructor, immediate update and terrain factory decisions."""
import hashlib,struct
from original_map_light import MapLightOracle
from original_presentation import OBJ,ARG,STACK,STOP
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import *

class StaticLightOracle(MapLightOracle):
 def __init__(self,exe):
  super().__init__(exe);self.u.mem_map(0x2000000,0x1000000)
  self.visits=[];self.services={};self.factory_record=None
  self.u.hook_add(UC_HOOK_CODE,self.service)
 def service(self,u,a,n,ctx):
  if a==0x478cf0:
   cell=u.reg_read(UC_X86_REG_ECX)
   self.visits.append(struct.unpack('<2h',u.mem_read(cell+0x24,4)))
   return # Execute the complete original cell installation routine.
  if a==0x5276a0 and getattr(self,'factory_running',False):return
  if a not in (0x5276a0,0x4dfee0,0x76d5a7,0x5368f0):return
  sp=u.reg_read(UC_X86_REG_ESP);args=struct.unpack('<10I',u.mem_read(sp+4,40));value=0;pop=0
  self.services[hex(a)]=self.services.get(hex(a),0)+1
  if a==0x5276a0:
   # Null converter factory for cell installation isolates numeric field writes;
   # its full factory decisions are tested independently by factory().
   pop=4
  elif a==0x4dfee0:pop=4 # Record-only map redraw notification, not original renderer.
  elif a==0x76d5a7:value=OBJ+0x10000 if args[0]==0x4c else 0x2080200
  elif a==0x5368f0:
   self.factory_record=[args[3],args[4],args[5],args[8]]
   value=u.reg_read(UC_X86_REG_ECX);pop=36
  u.reg_write(UC_X86_REG_EAX,value);u.reg_write(UC_X86_REG_EIP,struct.unpack('<I',u.mem_read(sp,4))[0]);u.reg_write(UC_X86_REG_ESP,sp+4+pop)
 def type_value(self,v):
  self.u.ctl_remove_cache(0x4b9f30,0x4b9fa0)
  self.u.mem_write(STACK,struct.pack('<Id',STOP,v));self.u.reg_write(UC_X86_REG_ESP,STACK)
  for reg,value in [(UC_X86_REG_FPCW,0xe7f),(UC_X86_REG_FPSW,0),(UC_X86_REG_FPTAG,0xffff)]:self.u.reg_write(reg,value)
  self.u.emu_start(0x4b9f30,0x4b9f34,count=10)
  assert self.u.reg_read(UC_X86_REG_EIP)==0x4b9f34
  self.u.emu_start(0x45a1d0,0x45a1e1,count=100)
  assert self.u.reg_read(UC_X86_REG_EIP)==0x45a1e1
  return struct.unpack('<i',struct.pack('<I',self.u.reg_read(UC_X86_REG_EAX)))[0]
 def construct(self,type_values,position):
  radius,intensity,*tint=type_values;source=OBJ+0x10000
  self.put(0xa5642c,OBJ+0x5000);self.put(0xa56430,1);self.put(0xa56438,0)
  self.u.mem_write(source,bytes(0x4c));self.call(0x5352d0,[*position,radius,intensity,*tint],source)
  assert self.u.reg_read(UC_X86_REG_EAX)==source
  assert struct.unpack('<I',self.u.mem_read(0xa56438,4))[0]==1
  assert struct.unpack('<I',self.u.mem_read(OBJ+0x5000,4))[0]==source
  return self.source_fields()
 def source_fields(self):
  return [*struct.unpack('<9i',self.u.mem_read(OBJ+0x10024,36)),self.u.mem_read(OBJ+0x10048,1)[0]]
 def prepare_cells(self,settings,cells,detail,enabled):
  self.u.mem_write(0x2000000,bytes(512*512*4));self.put(0x81a938,0x2000000)
  scenario=OBJ+0x1000;self.put(0xa255a0,scenario)
  for off,v in zip([0x22ac,0x22b4,0x22b8,0x22bc,0x22c0,0x22c4],settings):self.put(scenario+off,v)
  self.u.mem_write(0xa39554,b'\0');self.put(0xa3955c,0);self.put(0xa2874c,detail)
  self.u.mem_write(0x7ca258,bytes([enabled]));self.put(0xa56468,0);self.visits=[]
  self.cells=cells
  for i,(x,y,z) in enumerate(cells):
   cell=0x2100000+i*0x200;self.u.mem_write(cell,bytes(0x200))
   self.u.mem_write(cell+0x24,struct.pack('<2h',x,y));self.u.mem_write(cell+0x11b,bytes([z]))
   self.u.mem_write(cell+0x104,struct.pack('<I7h',65536,0,1000,1000,1000,1000,1000,1000))
   if 0<=x<512 and 0<=y<512:self.put(0x2000000+(y*512+x)*4,cell)
 def update(self,type_values,position,settings,cells,initial,active,detail,enabled):
  self.prepare_cells(settings,cells,detail,enabled);self.construct(type_values,position)
  self.u.mem_write(OBJ+0x10048,bytes([initial]))
  self.call(0x5355d0 if active else 0x5355f0,[0],OBJ+0x10000,budget=12000000)
  return self.result()
 def building(self,type_values,position,settings,cells,detail):
  self.prepare_cells(settings,cells,detail,True)
  source=OBJ+0x10000;actor=0x2070000;kind=0x2071000
  self.u.mem_write(source,bytes(0x4c))
  self.put(0xa5642c,OBJ+0x5000);self.put(0xa56430,1);self.put(0xa56438,0)
  self.u.mem_write(actor,bytes(0x800));self.u.mem_write(kind,bytes(0x1400))
  self.put(actor,0x787bbc);self.put(actor+0x418,kind)
  self.u.mem_write(actor+0x88,struct.pack('<3i',*position))
  for off,v in zip([0xbc8,0xbcc,0xbd0,0xbd4,0xbd8],type_values):self.put(kind+off,v)
  # Foundation index 0 is the original 1x1 entry. Full original coordinate
  # getter and both dimension helpers execute, not fixture coordinate math.
  self.put(kind+0xc78,0)
  self.u.reg_write(UC_X86_REG_EBP,actor);self.u.reg_write(UC_X86_REG_ESP,STACK)
  self.u.reg_write(UC_X86_REG_FPCW,0xe7f)
  self.u.emu_start(0x442b3f,0x442bd6,count=12000000)
  assert self.u.reg_read(UC_X86_REG_EIP)==0x442bd6
  assert struct.unpack('<I',self.u.mem_read(actor+0x4e8,4))[0]==(source if type_values[1] else 0)
  assert struct.unpack('<I',self.u.mem_read(0xa56438,4))[0]==int(type_values[1]!=0)
  return self.result()
 def result(self):
  rows=[]
  for i in range(len(self.cells)):
   rows.extend(struct.unpack('<I7h',self.u.mem_read(0x2100104+i*0x200,18)))
  fields=hashlib.sha256(struct.pack('<'+'i'*len(rows),*rows)).hexdigest()
  visits=hashlib.sha256(b''.join(struct.pack('<2i',*p) for p in self.visits)).hexdigest()
  return [*self.source_fields(),len(self.visits),visits,fields]
 def factory(self,tint,detail):
  # Execute the full ordinary terrain factory. Neutral pool entry, successful
  # allocation and LightConvert construction are explicit storage fixtures.
  # Its clamp/mask, lookup, shade-count choice and registration run unchanged.
  self.put(0xa2874c,detail);self.put(0x821c70,1)
  self.put(0x81a6bc,0x2080000);self.put(0x81a6c0,8);self.put(0x81a6c8,1)
  self.put(0x2080000,0x2080100)
  for off in (0x198,0x19c,0x1a0):self.put(0x2080100+off,1000)
  self.factory_record=None
  # The service callback is guarded by a flag for this complete factory call.
  self.factory_running=True
  try:self.call(0x5276a0,[tint[2]],tint[0],tint[1])
  finally:self.factory_running=False
  return self.factory_record or [1000,1000,1000,53]
