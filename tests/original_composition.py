# SPDX-License-Identifier: GPL-3.0-or-later
"""Original world projection and complete flat unit/TMP composition on original BSurface methods."""
import struct
from original_raster import RasterOracle
from original_presentation import ARG,STACK
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import *
class CompositionOracle(RasterOracle):
 def __init__(self,exe):
  super().__init__(exe);self.u.mem_map(0x1600000,0x400000)
  for fn in [0x6975d0,0x697660,0x697930]:self.call(fn)
  self.scale=struct.unpack('<d',self.u.mem_read(0xaa5f70,8))[0]
  # Run original alpha table creation up to registration; allocator is research fixture.
  self.u.reg_write(UC_X86_REG_ESP,STACK);self.u.reg_write(UC_X86_REG_EDI,53)
  self.u.emu_start(0x41e40e,0x41e475,count=2000000)
  if self.u.reg_read(UC_X86_REG_EIP)!=0x41e475:raise RuntimeError('Alpha construction did not finish')
  self.alpha_map=self.u.reg_read(UC_X86_REG_EBP)

 def surface(self,obj,w,h,bpp,data):
  for off,v in [(0,0x785ef8),(4,w),(8,h),(12,0),(16,bpp),(20,data),(24,w*h*bpp)]:self.put(obj+off,v)
 def blit(self,w,h,source,src_width,src_height,srcbox,location,clip,zshift,brightness,colors,depth,alpha,palette):
  DEST=0x1600000;SOURCE=DEST+0x100;ZSURF=DEST+0x200;ASURF=DEST+0x300;Z=DEST+0x400;A=DEST+0x500;CVT=DEST+0x600;BLIT=DEST+0x900
  COLOR=0x1700000;ZDATA=0x1780000;ADATA=0x1800000;SDATA=0x1880000;PAL=0x1900000
  self.surface(DEST,w,h,2,COLOR);self.surface(SOURCE,src_width,src_height,1,SDATA);self.surface(ZSURF,w,h,2,ZDATA);self.surface(ASURF,w,h,2,ADATA)
  for obj,surface,data in [(Z,ZSURF,ZDATA),(A,ASURF,ADATA)]:
   for off,v in [(4,0),(16,0),(20,surface),(24,data),(28,data+w*h*2),(32,w*h*2),(36,32768),(40,w),(44,h)]:self.put(obj+off,v)
  self.put(0x821f8c,Z);self.put(0x8198d4,A)
  self.u.mem_write(COLOR,struct.pack('<'+'H'*len(colors),*colors));self.u.mem_write(ZDATA,struct.pack('<'+'H'*len(depth),*depth));self.u.mem_write(ADATA,struct.pack('<'+'H'*len(alpha),*alpha));self.u.mem_write(SDATA,bytes(source))
  self.u.mem_write(PAL,struct.pack('<'+'H'*len(palette),*palette));self.put(BLIT,0x78920c);self.put(BLIT+4,PAL);self.put(BLIT+8,self.alpha_map)
  self.put(CVT+8,1);self.put(CVT+0x98,BLIT);self.call(0x485880,[0x2800],CVT);assert self.u.reg_read(UC_X86_REG_EAX)==BLIT
  self.u.mem_write(ARG,struct.pack('<10i',*srcbox,*location,*clip));
  self.call(0x49ef70,[SOURCE,ARG,ARG+16,ARG+24,0,BLIT,zshift,2,brightness,0],DEST,CVT)
  return list(struct.unpack('<'+'H'*(w*h),self.u.mem_read(COLOR,w*h*2))),list(struct.unpack('<'+'H'*(w*h),self.u.mem_read(ZDATA,w*h*2)))

 def projection(self,x,y,z):
  self.u.mem_write(ARG,struct.pack('<3i',x,y,z));self.call(0x697c90,[ARG+16,ARG])
  return list(struct.unpack('<2i',self.u.mem_read(ARG+16,8)))
 def order(self,heading):
  unit=0x1100000;typeaddr=0x1101000;vt=0x1102000
  self.u.mem_write(unit,bytes(0x700));self.u.mem_write(typeaddr,bytes(0x700));self.put(unit,vt)
  self.put(vt+0x3d8,0x1202200)
  for off,angle in [(0x2f8,heading)]:self.put(unit+off,angle);self.put(unit+off+4,angle)
  for off in (0xb8,0xbc,0xc0,0xc4):self.put(typeaddr+off,1)
  calls=[]
  def record(u,address,n,ctx):
   if address!=0x1202200:return
   sp=u.reg_read(UC_X86_REG_ESP);model=struct.unpack('<I',u.mem_read(sp+4,4))[0];calls.append(model-typeaddr)
   u.reg_write(UC_X86_REG_EIP,struct.unpack('<I',u.mem_read(sp,4))[0]);u.reg_write(UC_X86_REG_ESP,sp+4+36)
  hook=self.u.hook_add(UC_HOOK_CODE,record)
  self.u.reg_write(UC_X86_REG_EBP,unit);self.u.reg_write(UC_X86_REG_EBX,typeaddr);self.u.reg_write(UC_X86_REG_ESI,unit+0x2f8);self.u.reg_write(UC_X86_REG_ESP,STACK)
  self.u.reg_write(UC_X86_REG_FPCW,0xe7f)
  self.u.emu_start(0x6f4a38,0x6f4b57,count=100000);self.u.hook_del(hook)
  if self.u.reg_read(UC_X86_REG_EIP)!=0x6f4b57:raise RuntimeError('Part order block did not finish')
  if calls not in ([0xb8,0xc0],[0xc0,0xb8]):raise RuntimeError(f'Unexpected part dispatch: {calls}')
  return int(calls==[0xb8,0xc0])


class TmpOracle(CompositionOracle):
 def __init__(self,exe):
  super().__init__(exe);self.tmpheader=0x16e0000
  self.u.hook_add(UC_HOOK_CODE,self.getter)
 def getter(self,u,a,n,ctx):
  if a!=0x1202100:return
  sp=u.reg_read(UC_X86_REG_ESP);u.reg_write(UC_X86_REG_EAX,self.tmpheader);u.reg_write(UC_X86_REG_EIP,struct.unpack('<I',u.mem_read(sp,4))[0]);u.reg_write(UC_X86_REG_ESP,sp+4)
 def tmp(self,blob,x,y,level,sub=0):
  # Establish real surfaces, palette and alpha buffer through the unit fixture.
  w=h=96;palette=[(s<<8)|i for s in range(53) for i in range(256)]
  self.blit(w,h,[0],1,1,[0,0,1,1],[0,0],[0,0,w,h],-1,1000,[0]*(w*h),[65535]*(w*h),[128]*(w*h),palette)
  TYPE=0x1601000;VT=TYPE+0x400;CVT=0x1600600
  self.put(TYPE,VT);self.put(VT+0x9c,0x1202100);self.put(TYPE+0x2c0,1)
  self.put(CVT+0x16c,53);self.put(CVT+0x170,0x1900000)
  self.u.mem_write(self.tmpheader,blob)
  cols,rows=struct.unpack_from('<II',blob)
  for i in range(cols*rows):
   p=struct.unpack_from('<I',blob,16+4*i)[0]
   if p:self.put(self.tmpheader+16+4*i,self.tmpheader+p)
  self.put(self.alpha_map+0x20004,100);self.put(0x824910,1);self.put(0x824904,TYPE+0x600);self.put(TYPE+0x600,self.alpha_map)
  self.put(0x821954,0);self.put(0x83b2e0,0xffff)
  args=[CVT,sub,0x1600000,x,y,0,0,w,h,level,1000,1,0,0,0,0,0]
  self.call(0x52a340,args,TYPE,budget=5000000)
  out=list(struct.unpack('<'+'H'*(w*h),self.u.mem_read(0x1700000,w*h*2)));z=list(struct.unpack('<'+'H'*(w*h),self.u.mem_read(0x1780000,w*h*2)))
  return out,z

class FlatDepthOracle:
 def __init__(self,exe):
  from original_movement import Oracle,UNIT,TYPE,VT
  self.o=Oracle(exe);o=self.o;o.begin(2688,2688,0,5,6)
  for fn in [0x6975d0,0x697660,0x697930]:o.call(fn,this=0)
  o.put(VT+0x1b8,0x5ccd40);o.put(0xa288f4,TYPE+0xd00);o.put(0xa3ab18,0);o.put(TYPE+0xd00,TYPE+0xc00)
  def dims():o.u.mem_write(o.arg(2),bytes(12));return o.arg(2)
  o.bind(0x5297a0,12,dims,'flat tile dimensions')
 def adjustment(self,height):
  from original_movement import UNIT
  self.o.put(UNIT+0x90,height);v=self.o.call(0x6c52c0,this=UNIT,budget=150000)
  return struct.unpack('<i',struct.pack('<I',v))[0]
