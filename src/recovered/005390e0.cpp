class Call_5390e0_0 {public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6();virtual unsigned int target();};
class Call_5390e0_1 {public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();virtual unsigned int target();};
class Leaf_5390e0 { public: unsigned int get(unsigned int a1); };
unsigned int Leaf_5390e0::get(unsigned int a1) { unsigned int r0 = ((Call_5390e0_0*)(a1))->target(); *(unsigned int*)((r0) + 4) = (unsigned int)this; *(unsigned int*)(((unsigned int)this) + 8) = r0; *(unsigned int*)(((unsigned int)this) + 4) = 0; unsigned int r1 = ((Call_5390e0_1*)((unsigned int)this))->target(); return r1; }
