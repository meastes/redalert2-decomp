extern "C" unsigned char data_7308e0_7af3cc[];
extern "C" unsigned char data_7308e0_7af1a4[];
class Call_7308e0_0 {public: unsigned int target();};
class Call_7308e0_1 {public: unsigned int target();};
class Leaf_7308e0 { public: unsigned int get(); };
unsigned int Leaf_7308e0::get() { *(unsigned int*)(((unsigned int)this)) = (unsigned int)data_7308e0_7af3cc; *(unsigned int*)((((unsigned int)this) + 8)) = (unsigned int)data_7308e0_7af1a4; unsigned int r0 = ((Call_7308e0_0*)(((unsigned int)this) + 8))->target(); unsigned int r1 = ((Call_7308e0_1*)((unsigned int)this))->target(); return r1; }
