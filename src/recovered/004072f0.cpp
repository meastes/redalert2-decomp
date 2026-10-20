
class Leaf_4072f0 { public: unsigned int get(); };
unsigned int Leaf_4072f0::get() { unsigned int ecx=(unsigned int)this, eax=0, edx=0; unsigned char al=0; if ((ecx & ecx) == 0) goto L4072ff; eax = *(unsigned int*)(ecx); if ((eax & eax) == 0) goto L407301; if (eax != *(unsigned int*)(eax + 8)) goto L407301; L4072ff:; eax = 0; L407301:; return eax; }
