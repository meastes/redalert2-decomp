
class Leaf_4e5440 { public: void get(unsigned int a1); };
void Leaf_4e5440::get(unsigned int a1) { unsigned int ecx = (unsigned int)this; unsigned int eax; unsigned int edx; eax = a1; edx = *(unsigned int*)(ecx + 0x24c); edx = (edx) + (eax); *(unsigned int*)(ecx + 0x24c) = edx; }
