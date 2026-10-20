
class Leaf_636e20 { public: unsigned int get(unsigned int a1); };
unsigned int Leaf_636e20::get(unsigned int a1) { unsigned int ecx = (unsigned int)this; unsigned int eax; unsigned int edx; eax = *(unsigned int*)(ecx + 0xcc); ecx = a1; eax = *(unsigned int*)(eax + ecx*4); return eax; }
