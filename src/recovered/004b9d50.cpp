
class Leaf_4b9d50 { public: unsigned int get(unsigned int a1, unsigned int a2); };
unsigned int Leaf_4b9d50::get(unsigned int a1, unsigned int a2) { unsigned int ecx=(unsigned int)this, eax=0, edx=0; unsigned char al=0; eax = a1; edx = *(unsigned int*)(ecx + 0x54); if (eax != edx) goto L4b9d62; *(unsigned int*)(ecx + 0x54) = 0; L4b9d62:; return eax; }
