extern "C" unsigned char data_728f40_7af194[];
extern "C" unsigned char data_728f40_7af1a4[];
class Call_728f40_0 {public: unsigned int target();};
class Call_728f40_1 {public: unsigned int target();};
class Leaf_728f40 { public: unsigned int get(); };
unsigned int Leaf_728f40::get() { *(unsigned int*)(((unsigned int)this)) = (unsigned int)data_728f40_7af194; *(unsigned int*)((((unsigned int)this) + 8)) = (unsigned int)data_728f40_7af1a4; unsigned int r0 = ((Call_728f40_0*)(((unsigned int)this) + 8))->target(); unsigned int r1 = ((Call_728f40_1*)((unsigned int)this))->target(); return r1; }
