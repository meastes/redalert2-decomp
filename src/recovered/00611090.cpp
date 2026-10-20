
class Leaf_611090 { public: unsigned int get(unsigned int a1); };
unsigned int Leaf_611090::get(unsigned int a1) { unsigned int ecx = (unsigned int)this; unsigned int eax; unsigned int edx; eax = *(unsigned int*)(ecx + 4); ecx = a1; edx = *(unsigned int*)(eax + ecx*4); eax = *(unsigned int*)(edx); return eax; }
