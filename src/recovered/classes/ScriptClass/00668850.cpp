class Call_668850_0 {public: unsigned int target(unsigned int p0);};
class Call_668850_1 {public: unsigned int target(unsigned int p0);};
class Leaf_668850 { public: unsigned int get(unsigned int a1); };
unsigned int Leaf_668850::get(unsigned int a1) { unsigned int r0 = ((Call_668850_0*)((unsigned int)this))->target((unsigned int)(a1)); unsigned int r1 = ((Call_668850_1*)(a1))->target((unsigned int)(*(unsigned int*)(((unsigned int)this) + 0x2c))); return r1; }
