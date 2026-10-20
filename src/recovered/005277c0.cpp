
class Leaf_5277c0 { public: unsigned int get(unsigned int a1); };
unsigned int Leaf_5277c0::get(unsigned int a1) { unsigned int ecx=(unsigned int)this, eax=0, edx=0; unsigned char al=0; eax = *(unsigned int*)(ecx + 0x4c); if ((eax & eax) == 0) goto L5277de; ecx = a1; eax += 0x4c; edx = *(unsigned int*)(ecx); *(unsigned int*)(eax) = edx; edx = *(unsigned int*)(ecx + 4); *(unsigned int*)(eax + 4) = edx; ecx = *(unsigned int*)(ecx + 8); *(unsigned int*)(eax + 8) = ecx; L5277de:; return eax; }
