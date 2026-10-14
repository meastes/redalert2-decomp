# SPDX-License-Identifier: GPL-3.0-or-later
"""Hash-pinned healthy Terrain caller and complete ordinary format-3 SHP draws.
Heap/free, map lookup and actor virtual image are explicit isolation services.
Original shape/clipping/BSurface/RLE spans and LightConvert execute unchanged.
"""
import struct
from original_unit_light import UnitLightOracle
from original_presentation import ARG
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import *

class SceneryOracle(UnitLightOracle):
 def __init__(self,exe,palette):
  super().__init__(exe)
  self.put(0x83b2e0,0x39e77bef) # supplied RGB565 masks, previously recovered
  self.scheme([0,0,0],palette,palette)
  self.cvt=struct.unpack('<I',self.u.mem_read(0x1b4030c,4))[0]
  self.body_blitter=struct.unpack('<I',self.u.mem_read(self.cvt+0x158,4))[0]
  self.shadow_blitter=struct.unpack('<I',self.u.mem_read(self.cvt+0x114,4))[0]
  self.put(self.shadow_blitter+4,0x7bef)
 def inputs(self,frames,height,light,location=(13,-17),clip=(4,3,90,80),render_full=False,canvas=(155,155)):
  actor=0x1b10000;kind=0x1b11000;vt=0x1b12000;cell=0x1b13000;shape=0x1b90000
  self.u.mem_write(actor,bytes(0x200));self.u.mem_write(kind,bytes(0x400));self.u.mem_write(cell,bytes(0x200));self.u.mem_write(vt,bytes(0x200))
  self.put(actor,vt);self.put(actor+0xb0,kind);self.put(actor+0x6c,2)
  self.put(actor+0x88,10*256+128);self.put(actor+0x8c,11*256+128);self.put(actor+0x90,height)
  self.put(vt+0x1a0,0x41b320);self.put(vt+0x1b8,0x5ccd40);self.put(vt+0x68,0x1202300)
  self.put(cell+0x34,self.cvt);self.u.mem_write(cell+0x10a,struct.pack('<h',123));self.u.mem_write(cell+0x10c,struct.pack('<h',light))
  self.u.mem_write(shape,struct.pack('<4H',0,*canvas,frames));self.u.mem_write(0x7c3965,b'\1');self.put(0x821c7c,0x1600000)
  self.u.mem_write(ARG,struct.pack('<6i',*location,*clip));records=[]
  def service(u,a,n,ctx):
   if a not in (0x5453b0,0x1202300,0x49ea80):return
   sp=u.reg_read(UC_X86_REG_ESP);args=struct.unpack('<13I',u.mem_read(sp+4,52));pop=4;value=cell
   if a==0x1202300:value=shape;pop=0
   elif a==0x49ea80:
    signed=lambda x:struct.unpack('<i',struct.pack('<I',x))[0]
    assert args[0]==shape and args[5]==0 and args[9:]==(0,0,0,0)
    assert u.reg_read(UC_X86_REG_EDX)==self.cvt and u.reg_read(UC_X86_REG_ECX)==0x1600000
    assert struct.unpack('<2i',u.mem_read(args[2],8))==tuple(location)
    assert struct.unpack('<4i',u.mem_read(args[3],16))==tuple(clip)
    records.append([signed(args[i]) for i in (1,4,6,7,8)]);pop=52;value=0
    if render_full:return # Execute the original shape draw, with no redirection.
   u.reg_write(UC_X86_REG_EAX,value);u.reg_write(UC_X86_REG_EIP,struct.unpack('<I',u.mem_read(sp,4))[0]);u.reg_write(UC_X86_REG_ESP,sp+4+pop)
  hook=self.u.hook_add(UC_HOOK_CODE,service)
  try:self.call(0x6d8b00,[ARG,ARG+8],actor)
  finally:self.u.hook_del(hook)
  assert len(records)==2
  return [v for record in records for v in record]
 def scene(self,blob,w,h,location,clip,height,light,colors,depth,alpha,palette):
  self.blit(w,h,[0],1,1,[0,0,1,1],[0,0],[0,0,w,h],-1,1000,colors,depth,alpha,palette)
  self.put(self.body_blitter+4,0x1900000);self.put(self.body_blitter+8,self.alpha_map)
  self.u.mem_write(0x1b90000,blob)
  self.inputs(2,height,light,location,clip,True,struct.unpack_from('<2H',blob,2))
  return [list(struct.unpack('<'+str(w*h)+'H',self.u.mem_read(addr,w*h*2))) for addr in (0x1700000,0x1780000)]
 def converter(self,primary,secondary,tint,shades):
  cvt=0x1b60000;pal=0x1b61000;other=0x1b62000;surface=0x1b43000
  self.u.mem_write(cvt,bytes(0x200));self.u.mem_write(pal,bytes(primary));self.u.mem_write(other,bytes(secondary))
  self.surface(surface,160,160,2,0x1700000)
  self.call(0x5368f0,[pal,other,surface,*tint,0,0,shades],cvt,budget=12000000)
  mask=struct.unpack('<I',self.u.mem_read(cvt+0x190,4))[0]
  assert set(self.u.mem_read(mask,256))=={1}
  table=struct.unpack('<I',self.u.mem_read(cvt+0x170,4))[0]
  values=list(struct.unpack('<'+str(shades*256)+'H',self.u.mem_read(table,shades*512)))
  return cvt,values
 def draw(self,blob,frame,w,h,location,clip,flags,z,gradient,brightness,colors,depth,alpha,palette,cvt=None):
  self.blit(w,h,[0],1,1,[0,0,1,1],[0,0],[0,0,w,h],-1,1000,colors,depth,alpha,palette)
  if cvt is None:
   cvt=self.cvt;self.put(self.body_blitter+4,0x1900000);self.put(self.body_blitter+8,self.alpha_map)
  shape=0x1b90000;self.u.mem_write(shape,blob);self.u.mem_write(ARG,struct.pack('<6i',*location,*clip))
  self.call(0x49ea80,[shape,frame,ARG,ARG+8,flags,0,z,gradient,brightness,0,0,0,0],0x1600000,cvt,budget=5000000)
  return [list(struct.unpack('<'+str(w*h)+'H',self.u.mem_read(addr,w*h*2))) for addr in (0x1700000,0x1780000)]
