extern "C" unsigned int global_5a1ac0_a710b0;
class Call_5a1ac0_0 {public: unsigned int target();};
class Leaf_5a1ac0 { public: unsigned int get(); };
unsigned int Leaf_5a1ac0::get() { global_5a1ac0_a710b0 = (unsigned int)this; unsigned int r0 = ((Call_5a1ac0_0*)(*(unsigned int*)(((unsigned int)this) + 0x10)))->target(); global_5a1ac0_a710b0 = 0; return r0; }
