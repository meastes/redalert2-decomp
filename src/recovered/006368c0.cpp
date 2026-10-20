class Call_6368c0_0 {public: unsigned int target(unsigned int p0);};
extern "C" unsigned char data_6368c0_79a7fc[];
extern "C" unsigned char data_6368c0_7a88e8[];
extern "C" unsigned char data_6368c0_7a88cc[];
extern "C" unsigned char data_6368c0_7a88c4[];
extern "C" unsigned char data_6368c0_7a88bc[];
class Leaf_6368c0 { public: unsigned int get(unsigned int a1); };
unsigned int Leaf_6368c0::get(unsigned int a1) { unsigned int r0 = ((Call_6368c0_0*)((unsigned int)this))->target((unsigned int)(a1)); *(unsigned int*)(((unsigned int)this) + 0xc8) = (unsigned int)data_6368c0_79a7fc; *(unsigned int*)(((unsigned int)this)) = (unsigned int)data_6368c0_7a88e8; *(unsigned int*)(((unsigned int)this) + 4) = (unsigned int)data_6368c0_7a88cc; *(unsigned int*)(((unsigned int)this) + 8) = (unsigned int)data_6368c0_7a88c4; *(unsigned int*)(((unsigned int)this) + 0xc) = (unsigned int)data_6368c0_7a88bc; return (unsigned int)this; }
