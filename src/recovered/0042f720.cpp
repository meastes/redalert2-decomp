class Call_42f720_0 {public: virtual void v0(); virtual void v1();virtual unsigned int target(unsigned int p0);};
class Call_42f720_1 {public: unsigned int target(unsigned int p0);};
class Leaf_42f720 { public: unsigned int get(unsigned int a1, unsigned int a2); };
unsigned int Leaf_42f720::get(unsigned int a1, unsigned int a2) { unsigned int r0 = ((Call_42f720_0*)((unsigned int)this))->target((unsigned int)(a1)); unsigned int r1 = ((Call_42f720_1*)((unsigned int)this))->target((unsigned int)(a2)); return r1; }
