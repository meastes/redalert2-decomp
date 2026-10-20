extern "C" unsigned char data_6d7500_8324e0[];
class Call_6d7500_0 {public: unsigned int target(unsigned int p0, unsigned int p1, unsigned int p2);};
class Leaf_6d7500 { public: unsigned int get(); };
unsigned int Leaf_6d7500::get() { unsigned int r0 = ((Call_6d7500_0*)((unsigned int)data_6d7500_8324e0))->target((unsigned int)((unsigned int)this), (unsigned int)(*(unsigned int*)(((unsigned int)this) + 0x1a0)), (unsigned int)(*(unsigned int*)(((unsigned int)this) + 0x1a4))); *(unsigned char*)(((unsigned int)this) + 0x37b) = 0; return r0; }
