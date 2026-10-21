extern "C" unsigned char data_5ae4f0_7a6e2c[];
class Call_5ae4f0_0 {public: unsigned int target();};
extern "C" unsigned char data_5ae4f0_7a6d3c[];
class Leaf_5ae4f0 { public: unsigned int get(); };
unsigned int Leaf_5ae4f0::get() { *(unsigned int*)(((unsigned int)this)) = (unsigned int)data_5ae4f0_7a6e2c; unsigned int r0 = ((Call_5ae4f0_0*)(((unsigned int)this) + 0x1c))->target(); *(unsigned int*)(((unsigned int)this)) = (unsigned int)data_5ae4f0_7a6d3c; return r0; }
