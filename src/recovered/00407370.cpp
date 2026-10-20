
class Leaf_407370 { public: void __fastcall get(unsigned int edx); };
void __fastcall Leaf_407370::get(unsigned int edx) { unsigned int ecx = (unsigned int)this; unsigned int eax; *(unsigned int*)(edx + 4) = ecx; eax = *(unsigned int*)(ecx); *(unsigned int*)(edx) = eax; *(unsigned int*)(ecx) = edx; ecx = *(unsigned int*)(edx); *(unsigned int*)(ecx + 4) = edx; }
