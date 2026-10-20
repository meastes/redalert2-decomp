
class Leaf_407380 { public: void get(); };
void Leaf_407380::get() { unsigned int ecx = (unsigned int)this; unsigned int eax; unsigned int edx; eax = *(unsigned int*)(ecx + 4); edx = *(unsigned int*)(ecx); *(unsigned int*)(eax) = edx; eax = *(unsigned int*)(ecx); edx = *(unsigned int*)(ecx + 4); *(unsigned int*)(eax + 4) = edx; *(unsigned int*)(ecx) = ecx; *(unsigned int*)(ecx + 4) = ecx; }
