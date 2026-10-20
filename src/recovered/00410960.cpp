class Call_410960_0 {public: unsigned int target(unsigned int p0);};
class Call_410960_1 {public: unsigned int target(unsigned int p0);};
class Call_410960_2 {public: unsigned int target(unsigned int p0);};
class Call_410960_3 {public: unsigned int target(unsigned int p0);};
class Leaf_410960 { public: unsigned int get(unsigned int a1); };
unsigned int Leaf_410960::get(unsigned int a1) { unsigned int r0 = ((Call_410960_0*)((unsigned int)this))->target((unsigned int)(a1)); unsigned int r1 = ((Call_410960_1*)(a1))->target((unsigned int)(((unsigned int)this) + 0x24)); unsigned int r2 = ((Call_410960_2*)(a1))->target((unsigned int)(((unsigned int)this) + 0x64)); unsigned int r3 = ((Call_410960_3*)(a1))->target((unsigned int)(((unsigned int)this + 0x3d))); return r3; }
