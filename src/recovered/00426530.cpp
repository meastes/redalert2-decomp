
class Leaf_426530 { public: unsigned int get(unsigned int a1, unsigned int a2); };
unsigned int Leaf_426530::get(unsigned int a1, unsigned int a2) { unsigned int ecx=(unsigned int)this, eax=0, edx=0; unsigned char al=0; eax = *(unsigned int*)(ecx + 0x290); edx = a1; if (eax != edx) goto L426548; *(unsigned int*)(ecx + 0x290) = 0; L426548:; return eax; }
