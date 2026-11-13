
class Leaf_72b8e0 { public: unsigned int get(); };
unsigned int Leaf_72b8e0::get() { unsigned int self = (unsigned int)this; unsigned int cursor; unsigned int spare; cursor = self; *(unsigned int*)(cursor + 8) = (*(unsigned int*)(cursor + 8)) - 1; return cursor; }
