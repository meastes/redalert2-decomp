
class Leaf_730430 { public: unsigned int get(); };
unsigned int Leaf_730430::get() { unsigned int self = (unsigned int)this; unsigned int result; unsigned int spare; result = self; *(unsigned int*)(result + 8) = (*(unsigned int*)(result + 8)) + 1; return result; }
