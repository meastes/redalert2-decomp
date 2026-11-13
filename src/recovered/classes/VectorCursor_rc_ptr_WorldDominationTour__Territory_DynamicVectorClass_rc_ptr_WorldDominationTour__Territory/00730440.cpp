
class Leaf_730440 { public: unsigned int get(); };
unsigned int Leaf_730440::get() { unsigned int self = (unsigned int)this; unsigned int result; unsigned int spare; result = self; *(unsigned int*)(result + 8) = (*(unsigned int*)(result + 8)) - 1; return result; }
