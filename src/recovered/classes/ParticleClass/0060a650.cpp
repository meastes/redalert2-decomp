class Call_60a650_0 {public: unsigned int target(unsigned int p0, unsigned int p1, unsigned int p2);};
class Leaf_60a650 { public: unsigned int get(unsigned int a1, unsigned int a2, unsigned int a3); };
unsigned int Leaf_60a650::get(unsigned int a1, unsigned int a2, unsigned int a3) { unsigned int r0 = ((Call_60a650_0*)(a2))->target((unsigned int)(a1), (unsigned int)(a2), (unsigned int)(a3)); *(unsigned char*)((a1) + 0x120) = 1; return r0; }
