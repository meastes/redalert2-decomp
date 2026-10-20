
class Leaf_6f1b00 { public: void __fastcall get(unsigned int edx); };
void __fastcall Leaf_6f1b00::get(unsigned int edx) { unsigned int ecx = (unsigned int)this; unsigned int eax; eax = *(unsigned int*)(ecx); eax = (eax) + (edx); *(unsigned int*)(ecx) = eax; eax = *(unsigned int*)(ecx + 4); eax = (eax) + (edx); *(unsigned int*)(ecx + 4) = eax; eax = edx + edx; edx = *(unsigned int*)(ecx + 8); edx = (edx) - (eax); *(unsigned int*)(ecx + 8) = edx; edx = *(unsigned int*)(ecx + 0xc); edx = (edx) - (eax); *(unsigned int*)(ecx + 0xc) = edx; }
