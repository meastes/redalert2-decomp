
class Leaf_465130 { public: unsigned int get(unsigned int a1, unsigned int a2); };
unsigned int Leaf_465130::get(unsigned int a1, unsigned int a2) { unsigned int ecx=(unsigned int)this, eax=0, edx=0; unsigned char al=0; eax = a1; edx = *(unsigned int*)(ecx + 0x2a8); if (eax != edx) goto L465148; *(unsigned int*)(ecx + 0x2a8) = 0; L465148:; return eax; }
