class Call_5a1910_0 {public: unsigned int target();};
class Call_5a1910_1 {public: unsigned int target(unsigned int p0);};
class Leaf_5a1910 { public: unsigned int get(unsigned int a1); };
unsigned int Leaf_5a1910::get(unsigned int a1) { unsigned int r0 = ((Call_5a1910_0*)(*(unsigned int*)((*(unsigned int*)(((unsigned int)this) + 0x10)))))->target(); unsigned int r1 = ((Call_5a1910_1*)(*(unsigned int*)((*(unsigned int*)(((unsigned int)this) + 0x10)))))->target((unsigned int)(a1)); return r1; }
