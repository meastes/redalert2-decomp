class Target_5a1b10 { public: unsigned int target(unsigned int p0, unsigned int p1); };
class Leaf_5a1b10 { public: unsigned int get(unsigned int a1, unsigned int a2); };
unsigned int Leaf_5a1b10::get(unsigned int a1, unsigned int a2) { return ((Target_5a1b10*)(*(unsigned int*)((unsigned int)(this) + 0x10)))->target((unsigned int)(a1), (unsigned int)(a2)); }
