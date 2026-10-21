extern "C" unsigned char data_730f80_7af3ec[];
class Call_730f80_0 {public: unsigned int target();};
class Call_730f80_1 {public: unsigned int target();};
class Call_730f80_2 {public: unsigned int target();};
class Leaf_730f80 { public: unsigned int get(); };
unsigned int Leaf_730f80::get() { *(unsigned int*)(((unsigned int)this)) = (unsigned int)data_730f80_7af3ec; unsigned int r0 = ((Call_730f80_0*)(((unsigned int)this) + 0x20))->target(); unsigned int r1 = ((Call_730f80_1*)(((unsigned int)this) + 0xc))->target(); unsigned int r2 = ((Call_730f80_2*)((unsigned int)this))->target(); return r2; }
