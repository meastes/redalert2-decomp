class Call_4e0960_0 {public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6();virtual unsigned int target();};
class Call_4e0960_1 {public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();virtual unsigned int target();};
class Leaf_4e0960 { public: unsigned int get(unsigned int a1); };
unsigned int Leaf_4e0960::get(unsigned int a1) { unsigned int r0 = ((Call_4e0960_0*)((unsigned int)this))->target(); unsigned int r1 = ((Call_4e0960_1*)((unsigned int)this))->target(); return r1; }
