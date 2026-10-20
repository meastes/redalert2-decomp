extern "C" unsigned char data_6d74d0_8324e0[];
class Call_6d74d0_0 {public: unsigned int target(unsigned int p0, unsigned int p1, unsigned int p2);};
class Leaf_6d74d0 { public: unsigned int get(); };
unsigned int Leaf_6d74d0::get() { unsigned int r0 = ((Call_6d74d0_0*)((unsigned int)data_6d74d0_8324e0))->target((unsigned int)((unsigned int)this), (unsigned int)(*(unsigned int*)(((unsigned int)this) + 0x1a0)), (unsigned int)(*(unsigned int*)(((unsigned int)this) + 0x1a4))); *(unsigned char*)(((unsigned int)this) + 0x37b) = 1; return r0; }
