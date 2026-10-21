class Call_724fe0_0 {public: unsigned int target(unsigned int p0);};
class Call_724fe0_1 {public: unsigned int target(unsigned int p0);};
class Call_724fe0_2 {public: unsigned int target(unsigned int p0);};
class Leaf_724fe0 { public: unsigned int get(unsigned int a1); };
unsigned int Leaf_724fe0::get(unsigned int a1) { unsigned int r0 = ((Call_724fe0_0*)((unsigned int)this))->target((unsigned int)(a1)); unsigned int r1 = ((Call_724fe0_1*)(a1))->target((unsigned int)(*(unsigned int*)(((unsigned int)this) + 0x24))); unsigned int r2 = ((Call_724fe0_2*)(a1))->target((unsigned int)(*(unsigned int*)(((unsigned int)this) + 0x38))); return r2; }
