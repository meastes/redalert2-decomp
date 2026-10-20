
class Leaf_525450 { public: unsigned int get(unsigned int a1, unsigned int a2, unsigned int a3); };
unsigned int Leaf_525450::get(unsigned int a1, unsigned int a2, unsigned int a3) { unsigned int ecx=(unsigned int)this, eax=0, edx=0; unsigned char al=0; eax = *(unsigned int*)(ecx + 0x48); if ((eax & eax) == 0) goto L525472; edx = a1; *(unsigned int*)(eax + 0x28) = edx; eax = *(unsigned int*)(ecx + 0x48); edx = a2; *(unsigned int*)(eax + 0x2c) = edx; eax = *(unsigned int*)(ecx + 0x48); ecx = a3; *(unsigned int*)(eax + 0x30) = ecx; L525472:; return eax; }
