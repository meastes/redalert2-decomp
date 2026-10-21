class Call_6b7110_0 {public: unsigned int target(unsigned int p0);};
class Call_6b7110_1 {public: unsigned int target(unsigned int p0);};
class Call_6b7110_2 {public: unsigned int target(unsigned int p0);};
class Leaf_6b7110 { public: unsigned int get(unsigned int a1); };
unsigned int Leaf_6b7110::get(unsigned int a1) { unsigned int r0 = ((Call_6b7110_0*)((unsigned int)this))->target((unsigned int)(a1)); unsigned int r1 = ((Call_6b7110_1*)(a1))->target((unsigned int)(*(unsigned int*)(((unsigned int)this) + 0x98))); unsigned int r2 = ((Call_6b7110_2*)(a1))->target((unsigned int)(*(unsigned int*)(((unsigned int)this) + 0x9c))); return r2; }
