
class Leaf_492cf0 { public: unsigned int get(unsigned int a1, unsigned int a2); };
unsigned int Leaf_492cf0::get(unsigned int a1, unsigned int a2) { unsigned int ecx = (unsigned int)this; unsigned int eax; unsigned int edx; eax = a1; ecx = a2; edx = *(unsigned int*)(eax + 4); edx = (edx) + (ecx); *(unsigned int*)(eax + 4) = edx; eax = 0; return eax; }
