# SPDX-License-Identifier: GPL-3.0-or-later
"""Original loader and full bounded section pipeline. Only file/heap services are substituted."""
import struct
from pathlib import Path
from original_presentation import PresentationOracle,ARG,STACK
from unicorn import UC_HOOK_CODE
from unicorn.x86_const import *
class RasterOracle(PresentationOracle):
 def __init__(self,exe):
  super().__init__(exe);self.u.mem_map(0x1200000,0x400000)
  self.alloc=0x1300000;self.file=b'';self.pos=0;self.counts={}
  self.put(0x1200000,0x1200100)
  for off,a in [(0x1c,0x1201000),(0x24,0x1201010),(0x28,0x1201020),(0x34,0x1201030)]:self.put(0x1200100+off,a)
  self.u.hook_add(UC_HOOK_CODE,self.hook)
 def hook(self,u,a,n,ctx):
  if a not in (0x76d5a7,0x76d2d5,0x1201000,0x1201010,0x1201020,0x1201030):return
  sp=u.reg_read(UC_X86_REG_ESP)
  def arg(n):return struct.unpack('<I',u.mem_read(sp+4+4*n,4))[0]
  nargs=0;value=0
  if a==0x76d5a7:
   value=self.alloc;self.alloc+=(arg(0)+15)&~15
  elif a==0x76d2d5:pass
  elif a==0x1201000:self.pos=0;value=1;nargs=4
  elif a==0x1201010:
   size=arg(1);data=self.file[self.pos:self.pos+size];self.pos+=len(data);u.mem_write(arg(0),data);value=len(data);nargs=8
  elif a==0x1201020:
   offset=struct.unpack('<i',struct.pack('<I',arg(0)))[0];self.pos=offset+(self.pos if arg(1)==1 else 0);value=self.pos;nargs=8
  elif a==0x1201030:pass
  else:return
  self.counts[hex(a)]=self.counts.get(hex(a),0)+1
  u.reg_write(UC_X86_REG_EAX,value);u.reg_write(UC_X86_REG_EIP,struct.unpack('<I',u.mem_read(sp,4))[0]);u.reg_write(UC_X86_REG_ESP,sp+4+nargs)
 def load(self,path):
  model=self.alloc;self.alloc+=32;self.file=Path(path).read_bytes();self.call(0x70dbc0,[0x1200000,0],model)
  assert self.u.reg_read(UC_X86_REG_EAX)==1
  return model
 def draw(self,model,matrix,vpl,shades):
  self.put(0xade070,0);self.put(0xade074,1);self.put(0x7e35d0,1)
  self.u.mem_write(0xadc068,vpl[784:])
  self.u.mem_write(0xae0870,bytes(shades));self.call(0x70bc30)
  self.u.mem_write(ARG,struct.pack('<12f',*matrix))
  self.call(0x70bf20,[0,ARG],model,0)
  self.call(0x70c340,ecx=ARG+128)
  words=struct.unpack('<24I',self.u.mem_read(0xac8848+0x28,96));walk=struct.unpack('<i',self.u.mem_read(0xac8848+12,4))[0]
  return bytes(self.u.mem_read(0xacae68,65536)),[*struct.unpack('<6i',self.u.mem_read(ARG+128,24)),walk,*words]
 def matrices(self,body,turret):
  unit=0x1100000;loco=0x1101000;key=0x1102000;out=ARG+512
  self.u.mem_write(unit,bytes(0x600));self.u.mem_write(loco,bytes(0x100));self.put(loco+12,unit)
  for offset,heading in [(0x2e0,body),(0x2f8,turret)]:self.put(unit+offset,heading);self.put(unit+offset+4,heading)
  self.put(key,0);self.call(0x49fc20,[loco+4,out,key]);bodybytes=bytes(self.u.mem_read(out,48))
  cache=struct.unpack('<I',self.u.mem_read(key,4))[0]
  self.u.mem_write(STACK+0x90,bodybytes);self.u.reg_write(UC_X86_REG_EBP,unit);self.u.reg_write(UC_X86_REG_ESP,STACK)
  self.u.emu_start(0x6f4744,0x6f47b4,count=50000)
  if self.u.reg_read(UC_X86_REG_EIP)!=0x6f47b4:raise RuntimeError('Turret block did not finish')
  turretbytes=bytes(self.u.mem_read(STACK+0x90,48))
  # Exact camera-init tail; its two degree constants are initialized by original routines.
  self.call(0x70c7b0);self.call(0x70c7d0);self.u.reg_write(UC_X86_REG_ESP,STACK)
  self.u.emu_start(0x70d6de,0x70d714,count=50000)
  if self.u.reg_read(UC_X86_REG_EIP)!=0x70d714:raise RuntimeError('Camera block did not finish')
  camerabytes=bytes(self.u.mem_read(0xadf208,48))
  return [struct.unpack('<12f',v) for v in (bodybytes,turretbytes,camerabytes)],list(struct.unpack('<36I',bodybytes+turretbytes+camerabytes)),cache
 def multiply(self,a,b):
  self.u.mem_write(ARG,struct.pack('<24f',*a,*b));self.call(0x58de30,[ARG+48],ARG+96,ARG)
  return struct.unpack('<12f',self.u.mem_read(ARG+96,48))
 def shades(self,model,matrix):
  self.u.mem_write(ARG,struct.pack('<12f',*matrix));self.call(0x58cd10,ecx=ARG+48)
  # The default light is initialized by the original helper, with its original angle.
  angle=struct.unpack('<I',self.u.mem_read(0x785cf0,4))[0];self.call(0x70ca10,[angle])
  self.call(0x710740);self.call(0x70bb30,[0,ARG,ARG+48,0x821dd0,0x40400000],model,0)
  return list(self.u.mem_read(0xae0870,256))
