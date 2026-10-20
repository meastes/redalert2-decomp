
class Leaf_407310 { public: unsigned int get(); };
unsigned int Leaf_407310::get() { unsigned int ecx=(unsigned int)this, eax=0, edx=0; unsigned char al=0; if ((ecx & ecx) == 0) goto L40731f; eax = *(unsigned int*)(ecx); if ((eax & eax) == 0) goto L407321; if (eax != *(unsigned int*)(eax + 8)) goto L407321; L40731f:; eax = 0; L407321:; return eax; }
