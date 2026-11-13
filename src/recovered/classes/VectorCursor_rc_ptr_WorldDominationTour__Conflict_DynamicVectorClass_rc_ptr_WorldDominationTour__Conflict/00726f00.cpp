
class Leaf_726f00 { public: unsigned int get(); };
unsigned int Leaf_726f00::get() { unsigned int self = (unsigned int)this; unsigned int cursor; unsigned int spare; cursor = self; *(unsigned int*)(cursor + 8) = (*(unsigned int*)(cursor + 8)) - 1; return cursor; }
