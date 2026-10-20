
class Leaf_6f1ae0 { public: unsigned int __fastcall get(unsigned int edx); };
unsigned int __fastcall Leaf_6f1ae0::get(unsigned int edx) { unsigned int ecx = (unsigned int)this; unsigned int eax; eax = ecx; ecx = *(unsigned int*)(edx); edx = *(unsigned int*)(edx + 4); *(unsigned int*)(eax) = ecx; *(unsigned int*)(eax + 4) = edx; return eax; }
