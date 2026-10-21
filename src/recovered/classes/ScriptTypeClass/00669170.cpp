class Call_669170_0 {public: unsigned int target(unsigned int p0);};
class Call_669170_1 {public: unsigned int target(unsigned int p0);};
class Leaf_669170 { public: unsigned int get(unsigned int a1); };
unsigned int Leaf_669170::get(unsigned int a1) { unsigned int r0 = ((Call_669170_0*)((unsigned int)this))->target((unsigned int)(a1)); unsigned int r1 = ((Call_669170_1*)(a1))->target((unsigned int)(*(unsigned int*)(((unsigned int)this) + 0xa0))); return r1; }
