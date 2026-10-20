
class Leaf_621de0 { public: unsigned int get(unsigned int a1, unsigned int a2); };
unsigned int Leaf_621de0::get(unsigned int a1, unsigned int a2) { unsigned int ecx=(unsigned int)this, eax=0, edx=0; unsigned char al=0; eax = *(unsigned int*)(ecx + 0x2b4); edx = a1; if (eax != edx) goto L621df8; *(unsigned int*)(ecx + 0x2b4) = 0; L621df8:; return eax; }
