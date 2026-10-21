class Call_669630_0 {public: unsigned int target();};
class Call_669630_1 {public: unsigned int target(unsigned int p0, unsigned int p1);};
class Leaf_669630 { public: unsigned int get(unsigned int a1, unsigned int a2); };
unsigned int Leaf_669630::get(unsigned int a1, unsigned int a2) { unsigned int r0 = ((Call_669630_0*)((unsigned int)this))->target(); unsigned int r1 = ((Call_669630_1*)((unsigned int)this))->target((unsigned int)(a1), (unsigned int)(a2)); return r1; }
