
class Leaf_527800 { public: unsigned int get(); };
unsigned int Leaf_527800::get() { unsigned int ecx=(unsigned int)this, eax=0, edx=0; unsigned char al=0; eax = *(unsigned int*)(ecx + 0x48); if ((eax & eax) == 0) goto L52780e; *(unsigned char*)(eax + 0xc8) = 1; L52780e:; return eax; }
