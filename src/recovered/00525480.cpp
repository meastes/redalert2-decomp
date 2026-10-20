
class Leaf_525480 { public: unsigned int get(); };
unsigned int Leaf_525480::get() { unsigned int ecx=(unsigned int)this, eax=0, edx=0; unsigned char al=0; eax = *(unsigned int*)(ecx + 0x48); if ((eax & eax) == 0) goto L525499; edx = *(unsigned int*)(eax + 0x28); *(unsigned int*)(ecx + 0x64) = edx; edx = *(unsigned int*)(eax + 0x2c); *(unsigned int*)(ecx + 0x68) = edx; eax = *(unsigned int*)(eax + 0x30); *(unsigned int*)(ecx + 0x6c) = eax; L525499:; return eax; }
