extern "C" unsigned char data_72d1c0_7af34c[];
class Call_72d1c0_0 {public: unsigned int target();};
class Call_72d1c0_1 {public: unsigned int target();};
extern "C" unsigned char data_72d1c0_7af1a4[];
class Call_72d1c0_2 {public: unsigned int target();};
class Call_72d1c0_3 {public: unsigned int target();};
class Leaf_72d1c0 { public: unsigned int get(); };
unsigned int Leaf_72d1c0::get() { *(unsigned int*)(((unsigned int)this)) = (unsigned int)data_72d1c0_7af34c; unsigned int r0 = ((Call_72d1c0_0*)(((unsigned int)this) + 0x14))->target(); unsigned int r1 = ((Call_72d1c0_1*)(((unsigned int)this) + 0x10))->target(); *(unsigned int*)((((unsigned int)this) + 8)) = (unsigned int)data_72d1c0_7af1a4; unsigned int r2 = ((Call_72d1c0_2*)(((unsigned int)this) + 8))->target(); unsigned int r3 = ((Call_72d1c0_3*)((unsigned int)this))->target(); return r3; }
