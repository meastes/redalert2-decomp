extern "C" unsigned char data_60ec10_7a817c[];
class Call_60ec10_0 {public: unsigned int target(unsigned int p0);};
class Leaf_60ec10 { public: unsigned int get(unsigned int a1); };
unsigned int Leaf_60ec10::get(unsigned int a1) { *(unsigned int*)(((unsigned int)this)) = (unsigned int)data_60ec10_7a817c; unsigned int r0 = ((Call_60ec10_0*)((unsigned int)this))->target((unsigned int)(a1)); return (unsigned int)this; }
