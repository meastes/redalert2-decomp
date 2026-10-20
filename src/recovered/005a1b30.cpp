class Target_5a1b30 { public: unsigned int target(unsigned int p0); };
class Leaf_5a1b30 { public: unsigned int get(unsigned int a1); };
unsigned int Leaf_5a1b30::get(unsigned int a1) { return ((Target_5a1b30*)(*(unsigned int*)((unsigned int)(this) + 0x10)))->target((unsigned int)(a1)); }
