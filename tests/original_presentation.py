# SPDX-License-Identifier: GPL-3.0-or-later
"""Isolated original presentation kernels; no instruction patches or API stubs."""
import hashlib
import struct
from pathlib import Path
import pefile
from unicorn import Uc,UC_ARCH_X86,UC_MODE_32
from unicorn.x86_const import UC_X86_REG_ESP,UC_X86_REG_ECX,UC_X86_REG_EDX,UC_X86_REG_EBX,UC_X86_REG_EDI,UC_X86_REG_EBP,UC_X86_REG_EIP,UC_X86_REG_FPCW
from compare_original import EXPECTED

OBJ=0x1100000;PAL=OBJ+0x1000;MASK=OBJ+0x1400;SRC=OBJ+0x2000
FRAME=OBJ+0x4000;DEPTH=OBJ+0x7000;ZOBJ=OBJ+0xa000;OUT=OBJ+0x10000
ARG=OBJ+0x30000;STACK=OBJ+0x40000;STOP=OBJ+0x50000
class PresentationOracle:
    def __init__(self,exe):
        data=Path(exe).read_bytes()
        if hashlib.sha256(data).hexdigest()!=EXPECTED:raise ValueError('Unsupported executable hash')
        pe=pefile.PE(data=data);self.u=Uc(UC_ARCH_X86,UC_MODE_32)
        base=pe.OPTIONAL_HEADER.ImageBase
        if base!=0x400000:raise ValueError('Unsupported PE layout')
        self.u.mem_map(base,(pe.OPTIONAL_HEADER.SizeOfImage+4095)&~4095)
        for section in pe.sections:self.u.mem_write(base+section.VirtualAddress,section.get_data())
        self.u.mem_map(OBJ,0x60000)
    def put(self,address,value):self.u.mem_write(address,struct.pack('<I',value&0xffffffff))
    def call(self,address,args=(),ecx=0,edx=0,budget=4000000):
        self.u.mem_write(STACK,struct.pack('<'+'I'*(len(args)+1),STOP,*[x&0xffffffff for x in args]))
        self.u.reg_write(UC_X86_REG_ESP,STACK);self.u.reg_write(UC_X86_REG_ECX,ecx);self.u.reg_write(UC_X86_REG_EDX,edx)
        self.u.reg_write(UC_X86_REG_FPCW,0xe7f)
        self.u.emu_start(address,STOP,count=budget)
        if self.u.reg_read(UC_X86_REG_EIP)!=STOP:raise RuntimeError('Original routine exceeded instruction bound')
    def lighting(self,kind,light,view,intensity,single=False):
        self.u.mem_write(ARG,struct.pack('<6f',*light,*view));self.call(0x710740)
        if single:self.call(0x710480,ecx=ARG,edx=kind)
        else:self.call(0x710500,[struct.unpack('<I',struct.pack('<f',intensity))[0],kind],ARG,ARG+12)
        return list(self.u.mem_read(0xae0870,256))
    def palette(self,shades,tint,palette,mask):
        for off,value in [(0x16c,shades),(0x170,OUT),(0x188,PAL),(0x190,MASK)]:self.put(OBJ+off,value)
        self.u.mem_write(PAL,bytes(palette));self.u.mem_write(MASK,bytes(mask));self.put(0x7ca490,4)
        # Scalar channel consumers identify these globals: R, B, G (not R,G,B).
        for address,value in [(0x83b2c8,11),(0x83b2cc,3),(0x83b2d0,0),(0x83b2d4,3),(0x83b2d8,5),(0x83b2dc,2)]:self.put(address,value)
        self.call(0x536b30,[*tint,0],OBJ)
        return list(struct.unpack('<'+'H'*(shades*256),self.u.mem_read(OUT,shades*512)))
    def vpl(self,blob,color,shade):
        # Original scalar rasterizer's lookup block only. Projected coordinates
        # and scan conversion are deliberately outside this test boundary.
        self.u.mem_write(0xadc068,blob[784:]);self.u.mem_write(0xae0870,bytes([shade]))
        for reg,value in [(UC_X86_REG_EDX,0),(UC_X86_REG_EBX,color),(UC_X86_REG_EDI,0),(UC_X86_REG_EBP,0),(UC_X86_REG_ESP,STACK)]:self.u.reg_write(reg,value)
        self.u.emu_start(0x70f4c9,0x70f4fc,count=100)
        if self.u.reg_read(UC_X86_REG_EIP)!=0x70f4fc:raise RuntimeError('Lookup block did not finish')
        return [self.u.reg_read(UC_X86_REG_EDX)&255]
    def span(self,candidate,palette,source,destination,depth,start):
        self.put(OBJ+4,PAL);self.u.mem_write(PAL,struct.pack('<256H',*palette))
        if source:self.u.mem_write(SRC,bytes(source));self.u.mem_write(FRAME,struct.pack('<'+'H'*len(destination),*destination))
        self.u.mem_write(DEPTH,struct.pack('<'+'H'*len(depth),*depth))
        self.put(0x821f8c,ZOBJ);self.put(ZOBJ+0x1c,DEPTH+len(depth)*2);self.put(ZOBJ+0x20,len(depth)*2)
        self.call(0x487750,[FRAME,SRC,len(source),candidate,DEPTH+start*2,0,0,0],OBJ)
        return list(struct.unpack('<'+'H'*len(destination),self.u.mem_read(FRAME,2*len(destination))))+list(struct.unpack('<'+'H'*len(depth),self.u.mem_read(DEPTH,2*len(depth))))
