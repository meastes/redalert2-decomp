
class Leaf_6e6ba0 { public: unsigned int get(unsigned int a1, unsigned int a2); };
unsigned int Leaf_6e6ba0::get(unsigned int a1, unsigned int a2) { unsigned int ecx=(unsigned int)this, eax=0, edx=0; unsigned char al=0; eax = *(unsigned int*)(ecx + 0x28); edx = a1; if (eax != edx) goto L6e6bb1; eax = *(unsigned int*)(eax + 0x28); *(unsigned int*)(ecx + 0x28) = eax; L6e6bb1:; if (*(unsigned int*)(ecx + 0x30) != edx) goto L6e6bbd; *(unsigned int*)(ecx + 0x30) = 0; L6e6bbd:; return eax; }
