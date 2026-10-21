class Call_5d2500_0 {public: unsigned int target(unsigned int p0);};
extern "C" unsigned char data_5d2500_7a7498[];
extern "C" unsigned char data_5d2500_7a747c[];
extern "C" unsigned char data_5d2500_7a7474[];
extern "C" unsigned char data_5d2500_7a746c[];
class Leaf_5d2500 { public: unsigned int get(unsigned int a1); };
unsigned int Leaf_5d2500::get(unsigned int a1) { unsigned int r0 = ((Call_5d2500_0*)((unsigned int)this))->target((unsigned int)(a1)); *(unsigned int*)(((unsigned int)this)) = (unsigned int)data_5d2500_7a7498; *(unsigned int*)(((unsigned int)this) + 4) = (unsigned int)data_5d2500_7a747c; *(unsigned int*)(((unsigned int)this) + 8) = (unsigned int)data_5d2500_7a7474; *(unsigned int*)(((unsigned int)this) + 0xc) = (unsigned int)data_5d2500_7a746c; return (unsigned int)this; }
