
class Leaf_4e8300 { public: void get(unsigned int a1, unsigned int a2, unsigned int a3); };
void Leaf_4e8300::get(unsigned int a1, unsigned int a2, unsigned int a3) { unsigned int ecx = (unsigned int)this; unsigned int eax; unsigned int edx; eax = a3; edx = *(unsigned int*)(ecx + 0x34); *(unsigned int*)(ecx + 0x124) = eax; *(unsigned int*)(ecx + 0x24c) = eax; eax = a1; *(unsigned int*)(edx + 0xc0) = eax; *(unsigned int*)(ecx + 0x15f40) = eax; }
