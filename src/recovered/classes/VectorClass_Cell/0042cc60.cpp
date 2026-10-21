
class Leaf_42cc60 { public: void get(unsigned int a1, unsigned int a2); };
void Leaf_42cc60::get(unsigned int a1, unsigned int a2) { unsigned int ecx = (unsigned int)this; unsigned int eax; unsigned int edx; eax = *(unsigned int*)(ecx + 4); ecx = a2; edx = *(unsigned int*)(eax + ecx*4); eax = a1; *(unsigned int*)(eax) = edx; }
