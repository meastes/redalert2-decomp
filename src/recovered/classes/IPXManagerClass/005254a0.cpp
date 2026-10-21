
class Leaf_5254a0 { public: unsigned int get(); };
unsigned int Leaf_5254a0::get() { unsigned int ecx=(unsigned int)this, eax=0, edx=0; unsigned char al=0; eax = *(unsigned int*)(ecx + 0x48); if ((eax & eax) == 0) goto L5254bf; edx = *(unsigned int*)(ecx + 0x64); *(unsigned int*)(eax + 0x28) = edx; eax = *(unsigned int*)(ecx + 0x48); edx = *(unsigned int*)(ecx + 0x68); *(unsigned int*)(eax + 0x2c) = edx; eax = *(unsigned int*)(ecx + 0x48); ecx = *(unsigned int*)(ecx + 0x6c); *(unsigned int*)(eax + 0x30) = ecx; L5254bf:; return eax; }
