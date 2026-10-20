extern "C" unsigned char data_46ad90_a35d78[];
class Call_46ad90_0 {public: unsigned int target(unsigned int p0);};
class Call_46ad90_1 {public: unsigned int target(unsigned int p0, unsigned int p1, unsigned int p2);};
class Leaf_46ad90 { public: unsigned int get(unsigned int a1, unsigned int a2, unsigned int a3); };
unsigned int Leaf_46ad90::get(unsigned int a1, unsigned int a2, unsigned int a3) { unsigned int r0 = ((Call_46ad90_0*)((unsigned int)data_46ad90_a35d78))->target((unsigned int)(a3)); unsigned int r1 = ((Call_46ad90_1*)((unsigned int)this))->target((unsigned int)(a1), (unsigned int)(a2), (unsigned int)(r0)); return r1; }
