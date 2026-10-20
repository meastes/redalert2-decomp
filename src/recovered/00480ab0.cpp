
class Leaf_480ab0 { public: void get(unsigned int a1, unsigned int a2, unsigned int a3, unsigned int a4, unsigned int a5); };
void Leaf_480ab0::get(unsigned int a1, unsigned int a2, unsigned int a3, unsigned int a4, unsigned int a5) { unsigned int ecx = (unsigned int)this; unsigned int eax; unsigned int edx; eax = a1; edx = a2; *(unsigned int*)(ecx + 0x44) = eax; eax = a3; *(unsigned int*)(ecx + 0x48) = edx; edx = a4; *(unsigned int*)(ecx + 0x4c) = eax; eax = a5; *(unsigned int*)(ecx + 0x50) = edx; *(unsigned int*)(ecx + 0x54) = eax; }
