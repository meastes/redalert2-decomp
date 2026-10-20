extern "C" unsigned char data_60ebf0_7a817c[];
class Call_60ebf0_0 {public: unsigned int target(unsigned int p0);};
class Leaf_60ebf0 { public: unsigned int get(); };
unsigned int Leaf_60ebf0::get() { *(unsigned int*)(((unsigned int)this)) = (unsigned int)data_60ebf0_7a817c; unsigned int r0 = ((Call_60ebf0_0*)((unsigned int)this))->target((unsigned int)(0)); return (unsigned int)this; }
