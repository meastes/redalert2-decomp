
class Leaf_55a550 { public: void get(); };
void Leaf_55a550::get() { unsigned int ecx = (unsigned int)this; unsigned int eax; unsigned int edx; eax = *(unsigned int*)(ecx + 0xf0); *(unsigned int*)(ecx + 0x108) = 1; *(unsigned int*)(ecx + 0x10c) = eax; edx = eax - 1; *(unsigned int*)(ecx + 0x110) = edx; edx = *(unsigned int*)(ecx + 0x138); eax = (eax) << (0xb); eax = eax + edx + 4; *(unsigned int*)(ecx + 0x114) = eax; }
