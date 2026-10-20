extern "C" unsigned char data_41beb0_7cea34[];
class Call_41beb0_0 {public: unsigned int target();};
extern "C" unsigned char data_41beb0_7cea28[];
extern "C" unsigned int global_41beb0_83c554;
class Call_41beb0_1 {public: unsigned int target();};
extern "C" unsigned int global_41beb0_83c558;
class Leaf_41beb0 { public: unsigned int get(); };
unsigned int Leaf_41beb0::get() { unsigned int r0 = ((Call_41beb0_0*)((unsigned int)data_41beb0_7cea34))->target(); global_41beb0_83c554 = r0; unsigned int r1 = ((Call_41beb0_1*)((unsigned int)data_41beb0_7cea28))->target(); global_41beb0_83c558 = r1; return r1; }
