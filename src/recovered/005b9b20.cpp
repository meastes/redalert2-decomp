class Call_5b9b20_0 {public: unsigned int target(unsigned int p0);};
extern "C" unsigned char data_5b9b20_7a7314[];
class Leaf_5b9b20 { public: unsigned int get(unsigned int a1, unsigned int a2); };
unsigned int Leaf_5b9b20::get(unsigned int a1, unsigned int a2) { unsigned int r0 = ((Call_5b9b20_0*)(((unsigned int)this) + 4))->target((unsigned int)(a1)); *(unsigned int*)(((unsigned int)this)) = (unsigned int)data_5b9b20_7a7314; *(unsigned int*)(((unsigned int)this) + 8) = a2; return (unsigned int)this; }
