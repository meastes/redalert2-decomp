class Call_638be0_0 {public: virtual void v0(); virtual void v1();virtual unsigned int target(unsigned int p0);};
class Call_638be0_1 {public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6();virtual unsigned int target(unsigned int p0);};
class Leaf_638be0 { public: unsigned int get(unsigned int a1, unsigned int a2); };
unsigned int Leaf_638be0::get(unsigned int a1, unsigned int a2) { unsigned int r0 = ((Call_638be0_0*)((unsigned int)this))->target((unsigned int)(a1)); unsigned int r1 = ((Call_638be0_1*)((unsigned int)this))->target((unsigned int)(a2)); return r1; }
