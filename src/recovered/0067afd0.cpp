class Call_67afd0_0 {public: unsigned int target(unsigned int p0);};
class Call_67afd0_1 {public: unsigned int target(unsigned int p0);};
class Leaf_67afd0 { public: unsigned int get(unsigned int a1); };
unsigned int Leaf_67afd0::get(unsigned int a1) { unsigned int r0 = ((Call_67afd0_0*)((unsigned int)this))->target((unsigned int)(a1)); unsigned int r1 = ((Call_67afd0_1*)(a1))->target((unsigned int)(*(unsigned int*)(((unsigned int)this) + 0xa8))); return r1; }
