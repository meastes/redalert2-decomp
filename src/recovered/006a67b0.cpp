
class Leaf_6a67b0 { public: void get(unsigned int a1); };
void Leaf_6a67b0::get(unsigned int a1) { unsigned int scratch = (unsigned int)this; unsigned int out; unsigned int value; out = a1; value = *(unsigned int*)(scratch + 0xd64); *(unsigned int*)(out) = value; scratch = *(unsigned int*)(scratch + 0xd68); *(unsigned int*)(out + 4) = scratch; }
