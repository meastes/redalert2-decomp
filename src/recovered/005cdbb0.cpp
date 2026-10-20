class Call_5cdbb0_0 {public: unsigned int target();};
class Leaf_5cdbb0 { public: unsigned int get(unsigned int a1); };
unsigned int Leaf_5cdbb0::get(unsigned int a1) { unsigned int r0 = ((Call_5cdbb0_0*)((unsigned int)this))->target(); *(unsigned int*)(((unsigned int)this) + 0x4c) = a1; return a1; }
