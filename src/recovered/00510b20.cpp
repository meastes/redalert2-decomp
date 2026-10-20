
class Leaf_510b20 { public: unsigned int get(unsigned int a1); };
unsigned int Leaf_510b20::get(unsigned int a1) { unsigned int ecx = (unsigned int)this; unsigned int eax; unsigned int edx; eax = ecx; ecx = a1; *(unsigned int*)(eax) = ecx; ecx = 0; *(unsigned int*)(eax + 4) = ecx; *(unsigned int*)(eax + 8) = ecx; return eax; }
