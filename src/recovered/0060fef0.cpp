
class Leaf_60fef0 { public: unsigned int get(unsigned int a1); };
unsigned int Leaf_60fef0::get(unsigned int a1) { unsigned int ecx=(unsigned int)this, eax=0, edx=0; unsigned char al=0; eax = a1; edx = 0; *(unsigned int*)(ecx + 0x38) = eax; if (eax == edx) goto L60ff01; *(unsigned char*)(ecx + 0xc) = 1; L60ff01:; *(unsigned int*)(ecx + 0x13c) = edx; *(unsigned int*)(ecx + 0x140) = edx; return eax; }
