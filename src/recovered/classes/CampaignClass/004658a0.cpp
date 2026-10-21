class Call_4658a0_0 {public: unsigned int target(unsigned int p0);};
class Call_4658a0_1 {public: unsigned int target(unsigned int p0);};
class Call_4658a0_2 {public: unsigned int target(unsigned int p0);};
class Call_4658a0_3 {public: unsigned int target(unsigned int p0);};
class Leaf_4658a0 { public: unsigned int get(unsigned int a1); };
unsigned int Leaf_4658a0::get(unsigned int a1) { unsigned int r0 = ((Call_4658a0_0*)((unsigned int)this))->target((unsigned int)(a1)); unsigned int r1 = ((Call_4658a0_1*)(a1))->target((unsigned int)(*(unsigned int*)(((unsigned int)this) + 0x98))); unsigned int r2 = ((Call_4658a0_2*)(a1))->target((unsigned int)(((unsigned int)this) + 0x9c)); unsigned int r3 = ((Call_4658a0_3*)(a1))->target((unsigned int)(*(unsigned int*)(((unsigned int)this) + 0x29c))); return r3; }
