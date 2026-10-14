# SPDX-License-Identifier: GPL-3.0-or-later
"""Exact-build Unit key blocks and complete healthy lit wrapper/index decisions."""
import struct
from original_staging import StagingOracle
from original_presentation import STACK
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import *
class VoxelCacheOracle(StagingOracle):
 def __init__(self,exe):
  super().__init__(exe);self.services={};self.begin()
 def begin(self):
  self.actor=0x1601000;self.kind=0x1602000;self.vtable=0x1603000;self.index=0x1604000;self.model=0x1605000
  self.u.mem_write(self.actor,bytes(0x800));self.u.mem_write(self.kind,bytes(0xc00));self.u.mem_write(self.index,bytes(0xc0))
  self.put(self.actor,self.vtable)
  for off in [0x64,0x1bc,0x1c0,0x32c,0x80,0x2c]:self.put(self.vtable+off,0x1202200+off)
  self.put(self.vtable+0x3f8,0x6ccdf0)
  self.serial=0;self.events=[]
 def service(self,u,a,n,ctx):
  methods={0x1202200+off:off for off in [0x64,0x1bc,0x1c0,0x32c,0x80,0x2c]}
  if a not in methods and a not in (0x4f4660,0x6c7900,0x70baa0,0x68f720,0x6c7df0):return
  self.services[hex(a)]=self.services.get(hex(a),0)+1
  sp=u.reg_read(UC_X86_REG_ESP);args=struct.unpack('<9I',u.mem_read(sp+4,36));value=pop=0
  if a in methods:
   off=methods[a];pop=8 if off==0x64 else 0
   value=self.kind if off==0x80 else 1 if off==0x2c else 0
  elif a==0x4f4660:pass # healthy ordinary house query; ownership semantics excluded
  elif a==0x6c7900:
   self.events.append(['render',args[5],args[6],args[7]])
   u.mem_write(args[0],struct.pack('<6i',-3,-4,120,119,12,11));value=args[0];pop=32
  elif a==0x70baa0:value=0x1700000;pop=4
  elif a==0x68f720:
   self.serial+=1;value=0x1606000+self.serial*16;self.put(value,self.serial);self.events.append(['snapshot',self.serial]);pop=4
  elif a==0x6c7df0:
   self.events.append(['cached',struct.unpack('<I',u.mem_read(args[0],4))[0],args[3],args[4]]);pop=20
  u.reg_write(UC_X86_REG_EAX,value);u.reg_write(UC_X86_REG_EIP,struct.unpack('<I',u.mem_read(sp,4))[0]);u.reg_write(UC_X86_REG_ESP,sp+4+pop)
 def keys(self,loco,frame,heading,offset):
  self.u.mem_write(STACK,bytes(0x200));self.put(STACK+0x14,loco);self.put(STACK+0x38,frame)
  self.u.reg_write(UC_X86_REG_ESP,STACK)
  self.u.emu_start(0x6f42f1,0x6f4327,count=1000);assert self.u.reg_read(UC_X86_REG_EIP)==0x6f4327
  body=struct.unpack('<i',self.u.mem_read(STACK+0x14,4))[0]
  self.u.mem_write(self.actor+0x2f8,struct.pack('<6i',heading,heading,-1,0,0,1280));self.put(self.kind+0x63c,offset)
  hook=self.u.hook_add(UC_HOOK_CODE,self.service)
  try:
   self.u.reg_write(UC_X86_REG_EBP,self.actor);self.u.reg_write(UC_X86_REG_ESP,STACK)
   self.u.emu_start(0x6f445b,0x6f44ab,count=10000);assert self.u.reg_read(UC_X86_REG_EIP)==0x6f44ab
   turret=struct.unpack('<i',self.u.mem_read(STACK+0x1c,4))[0]
  finally:self.u.hook_del(hook)
  return [body,turret]
 def dispatch(self,key,available,disabled,valid,frame=0,brightness=1312):
  self.events=[];self.put(self.model,1 if valid else 0);self.put(self.model+4,1 if valid else 0)
  self.u.mem_write(self.kind+0xb5a,bytes([disabled]));self.u.mem_write(0xab7ef0,bytes(16))
  self.u.mem_write(0x1608000,struct.pack('<4i',0,0,256,256));self.u.mem_write(0x1608010,struct.pack('<2i',128,128))
  hook=self.u.hook_add(UC_HOOK_CODE,self.service)
  try:self.call(0x6c7120,[self.model,frame,key,self.index if available else 0,0x1608000,0x1608010,0x1608020,brightness,0x2800],self.actor)
  finally:self.u.hook_del(hook)
  pointer,count,capacity=struct.unpack('<3I',self.u.mem_read(self.index,12));hot=struct.unpack('<I',self.u.mem_read(self.index+16,4))[0]
  keys=[struct.unpack('<i',self.u.mem_read(pointer+i*8,4))[0] for i in range(count)]
  return self.events+[ ['state',count,capacity,self.u.mem_read(self.index+12,1)[0],struct.unpack('<i',self.u.mem_read(hot,4))[0] if hot else None,*keys] ]
