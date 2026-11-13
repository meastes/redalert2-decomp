
class Leaf_453e40 { public: unsigned int get(unsigned int a1, unsigned int a2, unsigned int a3); };
unsigned int Leaf_453e40::get(unsigned int a1, unsigned int a2, unsigned int a3) { unsigned int scratch = (unsigned int)this; unsigned int result; unsigned int value; result = scratch; scratch = a1; value = *(unsigned int*)(scratch); *(unsigned int*)(result) = value; scratch = *(unsigned int*)(scratch + 4); value = a2; *(unsigned int*)(result + 4) = scratch; scratch = a3; *(unsigned int*)(result + 8) = value; *(unsigned int*)(result + 0xc) = scratch; return result; }
