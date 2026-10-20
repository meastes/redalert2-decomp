
class Leaf_492360 { public: unsigned int get(unsigned int a1, unsigned int a2); };
unsigned int Leaf_492360::get(unsigned int a1, unsigned int a2) { unsigned int ecx = (unsigned int)this; unsigned int eax; unsigned int edx; eax = a1; ecx = a2; edx = *(unsigned int*)(eax + 0x1c); edx = (edx) + (ecx); *(unsigned int*)(eax + 0x1c) = edx; eax = 0; return eax; }
