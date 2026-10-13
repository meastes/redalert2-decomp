# SPDX-License-Identifier: GPL-3.0-or-later
"""Original palette-remap prefix, shadow projection/plot and complete shadow blit."""
import struct
from original_composition import CompositionOracle
from original_presentation import ARG,STACK,STOP
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import *

class ShadowColorOracle(CompositionOracle):
 def __init__(self,exe):
  super().__init__(exe)
  # Original initialization builds the flat/ramp shadow matrix table too.
  self.call(0x70cac0)
  # Avoid a previously translated block crossing the raster fixture's partial
  # camera-setup stop address (Unicorn cache detail, no instruction patch).
  self.u.ctl_remove_cache(0x70cac0,0x70d740)
 def hsv(self,color):
  self.u.mem_write(ARG,bytes(color));self.call(0x4fe400,[ARG+16],ARG)
  return list(self.u.mem_read(ARG+16,3))
 def remap(self,color,palette):
  self.u.mem_write(ARG,bytes(color));self.u.mem_write(ARG+1024,bytes(palette))
  self.u.mem_write(STACK,struct.pack('<3I',STOP,0,ARG+2048))
  for reg,val in [(UC_X86_REG_ESP,STACK),(UC_X86_REG_ECX,ARG),(UC_X86_REG_EDX,ARG+1024),(UC_X86_REG_FPCW,0xe7f)]:self.u.reg_write(reg,val)
  # Complete copy/ramp generation; stop before allocating LightConvert.
  self.u.emu_start(0x65a4f0,0x65a5ed,count=100000)
  if self.u.reg_read(UC_X86_REG_EIP)!=0x65a5ed:raise RuntimeError('ColorScheme prefix did not finish')
  return list(self.u.mem_read(ARG+2048,768))
 def offset(self,angle):
  self.call(0x70ca10,[struct.unpack('<I',struct.pack('<f',angle))[0]])
  return list(struct.unpack('<3I',self.u.mem_read(0x821d80,12)))
 def shadow_pose(self,heading):
  unit=0x1100000;loco=0x1101000;key=0x1102000;cell=0x1103000
  self.u.mem_write(unit,bytes(0x700));self.u.mem_write(loco,bytes(0x100));self.u.mem_write(cell,bytes(0x180))
  self.put(loco+12,unit);self.put(unit+0x2e0,heading);self.put(unit+0x2e4,heading);self.put(key,0)
  def flat(u,a,n,ctx):
   if a!=0x545340:return
   sp=u.reg_read(UC_X86_REG_ESP);u.reg_write(UC_X86_REG_EAX,cell);u.reg_write(UC_X86_REG_EIP,struct.unpack('<I',u.mem_read(sp,4))[0]);u.reg_write(UC_X86_REG_ESP,sp+8)
  hook=self.u.hook_add(UC_HOOK_CODE,flat)
  try:self.call(0x4a00d0,[loco+4,ARG,key])
  finally:self.u.hook_del(hook)
  return [*struct.unpack('<12I',self.u.mem_read(ARG,48)),struct.unpack('<I',self.u.mem_read(key,4))[0]]
 def shadow(self,model,pose,camera,offset,style,x,y):
  stencil=0
  if style>=0:
   stencil=0x1608000;pixels=0x1610000
   self.surface(stencil,256,256,1,pixels)
   self.u.mem_write(pixels,bytes(37 if (i*3+j*7+style)%5<2 else 0 for j in range(256) for i in range(256)))
  self.put(0x7e35d0,1);self.call(0x70bc30)
  self.u.mem_write(ARG,struct.pack('<24f',*pose,*camera));self.u.mem_write(ARG+128,struct.pack('<3f',*offset))
  # Original argument order is camera, then model; the model transform runs
  # first, its Z is flattened, then the camera transform runs.
  self.call(0x70bdc0,[0,ARG+48,ARG,ARG+128,stencil,x,y],model,0)
  corners=list(struct.unpack('<12I',self.u.mem_read(0xadae68+12,48)))
  self.call(0x70c340,ecx=ARG+192)
  return bytes(self.u.mem_read(0xacae68,65536)),[*struct.unpack('<6i',self.u.mem_read(ARG+192,24)),*corners]
 def shadow_blit(self,w,h,source,sw,sh,srcbox,loc,clip,z,colors,depth):
  # Reuse real surface/depth construction, then select the original shadow span.
  self.blit(w,h,source,sw,sh,srcbox,loc,clip,z,1000,colors,depth,[128]*(w*h),[0]*(53*256))
  self.u.mem_write(0x1700000,struct.pack('<'+'H'*len(colors),*colors))
  self.put(0x1600900,0x78939c);self.put(0x1600904,0x7bef);self.put(0x1600600+0x2c,0x1600900)
  self.call(0x485880,[0x2001],0x1600600);assert self.u.reg_read(UC_X86_REG_EAX)==0x1600900
  self.u.mem_write(ARG,struct.pack('<10i',*srcbox,*loc,*clip))
  self.call(0x49ef70,[0x1600100,ARG,ARG+16,ARG+24,0,0x1600900,z,2,1000,0],0x1600000,0x1600600)
  return list(struct.unpack('<'+'H'*(w*h),self.u.mem_read(0x1700000,w*h*2))),list(struct.unpack('<'+'H'*(w*h),self.u.mem_read(0x1780000,w*h*2)))
