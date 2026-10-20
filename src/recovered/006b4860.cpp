
class Leaf_6b4860 { public: unsigned int get(unsigned int a1, unsigned int a2); };
unsigned int Leaf_6b4860::get(unsigned int a1, unsigned int a2) { unsigned int ecx=(unsigned int)this, eax=0, edx=0; unsigned char al=0; eax = *(unsigned int*)(ecx + 0xa0); edx = a1; if (eax != edx) goto L6b487a; eax = *(unsigned int*)(eax + 0xa8); *(unsigned int*)(ecx + 0xa0) = eax; L6b487a:; return eax; }
