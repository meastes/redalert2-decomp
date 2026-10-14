# SPDX-License-Identifier: GPL-3.0-or-later
"""Exact-base Terrain strength prefix and complete theater image reload.
The base ObjectType loader, image loader and successful free are fixture services.
Original _makepath and the reload's iteration/guards/writes execute unchanged.
"""
import struct
from original_presentation import PresentationOracle,STACK,STOP
from unicorn import UC_HOOK_CODE,UC_HOOK_MEM_WRITE
from unicorn.x86_const import *

class TerrainTypeOracle(PresentationOracle):
 def __init__(self,exe):
  super().__init__(exe);self.u.mem_map(0x1e00000,0x20000)
 def string(self,p):return bytes(self.u.mem_read(p,128)).split(b'\0')[0].decode('ascii')
 def strength(self,current,stock):
  actor=0x1e00000;rules=0x1e10000;ini=0x1e18000
  self.u.mem_write(actor,bytes([0x5a])*0x300);self.put(actor+0xa0,current)
  before=bytes(self.u.mem_read(actor,0x300));self.put(0x821b68,rules);self.put(rules+0xe1c,stock)
  def service(u,a,n,ctx):
   if a!=0x5cfd50:return
   assert u.reg_read(UC_X86_REG_ECX)==actor
   sp=u.reg_read(UC_X86_REG_ESP);assert struct.unpack('<I',u.mem_read(sp+4,4))[0]==ini
   u.reg_write(UC_X86_REG_EAX,1);u.reg_write(UC_X86_REG_EIP,struct.unpack('<I',u.mem_read(sp,4))[0]);u.reg_write(UC_X86_REG_ESP,sp+8)
  hook=self.u.hook_add(UC_HOOK_CODE,service)
  try:
   self.u.mem_write(STACK,struct.pack('<2I',STOP,ini));self.u.reg_write(UC_X86_REG_ESP,STACK);self.u.reg_write(UC_X86_REG_ECX,actor)
   self.u.emu_start(0x6da7a0,0x6da7d9,count=100)
   assert self.u.reg_read(UC_X86_REG_EIP)==0x6da7d9
  finally:self.u.hook_del(hook)
  after=bytes(self.u.mem_read(actor,0x300));assert before[:0xa0]==after[:0xa0] and before[0xa4:]==after[0xa4:]
  return [struct.unpack('<i',after[0xa0:0xa4])[0]]
 def reload(self,force,requested,previous,items):
  types=0x1e00000;array=0x1e10000;events=[];before=[]
  self.u.mem_write(0xa28933,bytes([force]));self.put(0x7c396c,previous)
  self.put(0xa27f54,array);self.put(0xa27f60,len(items))
  for i,(name,theater,owned,image,loaded) in enumerate(items):
   p=types+i*0x300;self.put(array+i*4,p);self.u.mem_write(p,bytes([0x5a])*0x300)
   self.u.mem_write(p+0x24,name.encode()+b'\0');self.u.mem_write(p+0x1fc,bytes([theater]));self.u.mem_write(p+0xa8,bytes([owned]));self.put(p+0xa4,image)
   before.append(bytes(self.u.mem_read(p,0x300)))
  def service(u,a,n,ctx):
   if a not in (0x76d2d5,0x592370):return
   sp=u.reg_read(UC_X86_REG_ESP);kind=u.reg_read(UC_X86_REG_ESI);i=(kind-types)//0x300;assert kind==types+i*0x300 and 0<=i<len(items)
   if a==0x76d2d5:
    image=struct.unpack('<I',u.mem_read(sp+4,4))[0];assert image==items[i][3] and items[i][2];events.extend(['F',str(i),str(image)]);value=0
   else:
    assert bytes(u.mem_read(kind+0xa4,5))==bytes(5)
    events.extend(['L',str(i),self.string(u.reg_read(UC_X86_REG_ECX))]);value=items[i][4]
   u.reg_write(UC_X86_REG_EAX,value);u.reg_write(UC_X86_REG_EIP,struct.unpack('<I',u.mem_read(sp,4))[0]);u.reg_write(UC_X86_REG_ESP,sp+4)
  def write(u,access,address,size,value,ctx):
   if not types<=address<types+len(items)*0x300:return
   i=(address-types)//0x300;off=(address-types)%0x300
   assert (off,size) in ((0xa4,4),(0xa8,1)),(hex(address),size)
   events.extend(['W',str(i),str(int(off==0xa8)),str(value&((1<<(size*8))-1))])
  hooks=[self.u.hook_add(UC_HOOK_CODE,service),self.u.hook_add(UC_HOOK_MEM_WRITE,write)]
  try:self.call(0x6da5d0,ecx=requested,budget=100000)
  finally:
   for hook in hooks:self.u.hook_del(hook)
  result=[]
  for i,old in enumerate(before):
   after=bytes(self.u.mem_read(types+i*0x300,0x300));assert old[:0xa4]==after[:0xa4] and old[0xa9:]==after[0xa9:]
   result.extend([str(struct.unpack('<I',after[0xa4:0xa8])[0]),str(after[0xa8])])
  assert struct.unpack('<i',self.u.mem_read(0x7c396c,4))[0]==previous # caller owns current theater
  return result+events
