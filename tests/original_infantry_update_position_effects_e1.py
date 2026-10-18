# SPDX-License-Identifier: GPL-3.0-or-later
"""Unmodified joined500AA0 -> 4C7220 -> 6C2B40 ordinary-E1 execution."""
import struct
from original_infantry_update_position_e1 import (InfantryUpdatePositionE1Oracle,
 ARENA,SIZE,ACTOR,TYPE,TARGET,LOCOMOTOR,CURRENT,TARGET_CELL,START)
from verify_infantry_position_effects_e1 import RANGES,HELPERS
from unicorn import UC_HOOK_MEM_WRITE
from unicorn.x86_const import UC_X86_REG_ESP
SLOTS=0x3c00000;MAP=0x8324e0;SUPPLIED={0x508530,0x6c2990,0x548070,0x47bb30}
def pack(*v):return struct.pack('<'+'I'*len(v),*[x&0xffffffff for x in v])
def word16(v):return ((int(v/256)+0x8000)&0xffff)-0x8000
class InfantryUpdatePositionEffectsE1Oracle(InfantryUpdatePositionE1Oracle):
 def __init__(self,exe):
  super().__init__(exe);self.u.mem_map(SLOTS,0x100000);self.stores=[];self.u.hook_add(UC_HOOK_MEM_WRITE,self.store)
 def store(self,u,access,p,n,value,_):
  if not self.active:return
  if p in (ACTOR+0x59c,ACTOR+0x59a,ACTOR+0x32d,0xa35e24):
   value&=(1<<(8*n))-1;self.stores.append((p,n,value))
   if p==0xa35e24:self.trace.extend(('G',str(value)))
 def code(self,u,a,n,ctx):
  if not self.active:return super().code(u,a,n,ctx)
  if a in SUPPLIED:
   sp=u.reg_read(UC_X86_REG_ESP);self.counts['supplied.'+hex(a)]+=1
   if a==0x508530:self.trace.extend(('Q',str(self.word(sp+4))));self.ret(4,0)
   elif a==0x6c2990:self.trace.append('E');self.ret(0,0)
   elif a==0x548070:
    q=struct.unpack('<hh',u.mem_read(self.word(sp+4),4));self.trace.extend(('c',*map(str,q)));self.ret(4,CURRENT)
   else:self.trace.extend(('D','1'));self.ret(0,0)
   return
  if a==0x594770:return super().code(u,a,n,ctx)
  if a==0x4717b0 and self.word(u.reg_read(UC_X86_REG_ESP))!=0x4c7837:
   return super().code(u,a,n,ctx)
  if any(lo<=a<lo+size for lo,size in {**RANGES,**HELPERS}.items()):
   if a in RANGES:self.counts[hex(a)]+=1
   if a==0x41b320:self.trace.extend(('p',str(word16(self.signed(self.word(ACTOR+0x88)))),str(word16(self.signed(self.word(ACTOR+0x8c))))))
   elif a==0x4717b0:self.trace.extend(('e6','1'))
   elif a==0x55a660:
    sp=u.reg_read(UC_X86_REG_ESP);q=struct.unpack('<hh',u.mem_read(self.word(sp+4),4));self.trace.extend(('B',*map(str,q),str(self.word(sp+8)&255)))
   elif a==0x4cafe0:self.counts['active']+=1
   return
  return super().code(u,a,n,ctx)
 def run(self,f):
  u=self.u;u.mem_write(ARENA,bytes(SIZE));u.mem_write(SLOTS,bytes(0x100000));self.current=(f['x'],f['y'],f['z']);self.target=(f['tx'],f['ty'],f['tz'])
  self.put(ACTOR,0x7a3540);u.mem_write(ACTOR+0x88,pack(*self.current));self.put(ACTOR+0x98,2);self.put(ACTOR+0xa0,f['queued']);self.put(ACTOR+0x494,TARGET);self.put(ACTOR+0x5a8,TYPE);self.put(ACTOR+0x564,LOCOMOTOR);self.put(ACTOR+0x1f4,f['range']);self.put(ACTOR+0x418,-1)
  u.mem_write(ACTOR+0x79,b'\0');u.mem_write(ACTOR+0x7d,bytes([f['onMap']]));u.mem_write(ACTOR+0x32d,b'\0');u.mem_write(ACTOR+0x373,b'\0');u.mem_write(ACTOR+0x59a,bytes([f['state59a']]));u.mem_write(ACTOR+0x59c,bytes([f['state59c']]))
  self.put(TARGET,0x79db04);self.put(LOCOMOTOR,0x7aead8);u.mem_write(LOCOMOTOR+0x30,b'\1');self.put(CURRENT+0xec,7);self.put(TARGET_CELL+0xec,9);self.put(TYPE+0x538,0)
  self.put(CURRENT+0xe4,0);self.put(TARGET_CELL+0xe4,0);self.put(0xa40958,1);self.put(0xa35e24,0x12345678);self.put(0xa6fa1c,0x12345678)
  self.put(0x832618,SLOTS)
  shape=(56,3,19,50,44) if f['permission'] else (0,0,0,0,0)
  for off,value in zip((0xf0,0xf8,0xfc,0x100,0x104),shape):self.put(MAP+off,value)
  qx,qy=word16(f['x']),word16(f['y']);index=qy*512+qx
  if 0<=index<262144:self.put(SLOTS+index*4,CURRENT)
  self.trace=[];self.stores=[];self.active=True
  try:self.checked_call(START,[2],ACTOR,writes=[(ACTOR+0x59a,1),(ACTOR+0x59c,1),(ACTOR+0x32d,1),(0xa35e24,4),(0xa6fa1c,4)],inputs=[(TYPE,0x600),(TARGET,0x100),(LOCOMOTOR,0x100),(CURRENT,0x200),(TARGET_CELL,0x200)])
  finally:self.active=False
  expected=[] if not f['onMap'] else [(ACTOR+0x59c,1,0),(ACTOR+0x59a,1,0),(0xa35e24,4,0)]+([(ACTOR+0x32d,1,1)] if f['permission'] else [])
  if self.stores!=expected:raise AssertionError(('Joined Infantry E1 stores differ',self.stores))
  self.trace.extend(('X',str(u.mem_read(ACTOR+0x32d,1)[0])));self.counts[hex(START)]+=1;return self.trace
