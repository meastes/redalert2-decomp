class Call_61c560_0 {public: unsigned int target();};
extern "C" unsigned char data_61c560_a76920[];
extern "C" unsigned char data_61c560_7ebf0c[];
class Call_61c560_1 {public: unsigned int __fastcall target(unsigned int registerArg);};
extern "C" unsigned int global_61c560_a7691c;
class Leaf_61c560 { public: unsigned int get(); };
unsigned int Leaf_61c560::get() { unsigned int r0 = ((Call_61c560_0*)((unsigned int)this))->target(); unsigned int r1 = ((Call_61c560_1*)((unsigned int)data_61c560_7ebf0c))->target((unsigned int)((unsigned int)data_61c560_a76920)); global_61c560_a7691c = r1; return r1; }
