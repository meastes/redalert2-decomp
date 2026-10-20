class Call_483480_0 {public: unsigned int target(unsigned int p0);};
extern "C" unsigned char data_483480_79dea4[];
class Leaf_483480 { public: unsigned int get(unsigned int a1); };
unsigned int Leaf_483480::get(unsigned int a1) { unsigned int r0 = ((Call_483480_0*)((unsigned int)this))->target((unsigned int)(a1)); *(unsigned int*)(((unsigned int)this) + 0x24) = *(unsigned int*)((a1) + 0x24); *(unsigned int*)(((unsigned int)this) + 0x28) = *(unsigned int*)((a1) + 0x28); *(unsigned int*)(((unsigned int)this)) = (unsigned int)data_483480_79dea4; return (unsigned int)this; }
