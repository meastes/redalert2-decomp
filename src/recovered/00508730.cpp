
class Leaf_508730 { public: unsigned int get(); };
unsigned int Leaf_508730::get() { unsigned int ecx=(unsigned int)this, eax=0, edx=0; unsigned char al=0; eax = *(unsigned int*)(ecx + 0x5ac); if (eax == 6) goto L508745; if (eax == 3) goto L508745; if (eax != 0x11) goto L50874f; L508745:; *(unsigned int*)(ecx + 0x5ac) = 0xffffffff; L50874f:; return eax; }
