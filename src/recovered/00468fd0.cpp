class Call_468fd0_0 {public: unsigned int target();};
class Call_468fd0_1 {public: unsigned int target(unsigned int p0, unsigned int p1);};
extern "C" unsigned char data_468fd0_79a6a0[];
class Leaf_468fd0 { public: unsigned int get(); };
unsigned int Leaf_468fd0::get() { unsigned int r0 = ((Call_468fd0_0*)((unsigned int)this))->target(); unsigned int r1 = ((Call_468fd0_1*)(((unsigned int)this) + 0x54))->target((unsigned int)(0), (unsigned int)(0)); *(unsigned int*)(((unsigned int)this) + 0x60) = 0; *(unsigned int*)(((unsigned int)this)) = (unsigned int)data_468fd0_79a6a0; return (unsigned int)this; }
