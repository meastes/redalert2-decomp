
class Leaf_6bfa60 { public: unsigned int get(); };
unsigned int Leaf_6bfa60::get() { unsigned int ecx=(unsigned int)this, eax=0, edx=0; unsigned char al=0; eax = *(unsigned int*)(ecx + 0x9c); if (eax == -2) goto L6bfa80; if (eax != -1) goto L6bfa80; ecx = *(unsigned int*)(ecx + 0xdc); if ((ecx & ecx) == 0) goto L6bfa80; eax = *(unsigned int*)(ecx + 0x98); L6bfa80:; return eax; }
