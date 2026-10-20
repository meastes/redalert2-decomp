class Call_46fd30_0 {public: unsigned int target();};
extern "C" unsigned char data_46fd30_79a658[];
class Call_46fd30_1 {public: unsigned int target(unsigned int p0);};
class Leaf_46fd30 { public: unsigned int get(unsigned int a1); };
unsigned int Leaf_46fd30::get(unsigned int a1) { unsigned int r0 = ((Call_46fd30_0*)((unsigned int)this))->target(); *(unsigned char*)(((unsigned int)this) + 0x50) = 0; *(unsigned int*)(((unsigned int)this)) = (unsigned int)data_46fd30_79a658; unsigned int r1 = ((Call_46fd30_1*)((unsigned int)this))->target((unsigned int)(a1)); return (unsigned int)this; }
