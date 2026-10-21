class Target_524d90 { public: unsigned int target(unsigned int p0, unsigned int p1); };
class Leaf_524d90 { public: unsigned int get(unsigned int a1, unsigned int a2); };
unsigned int Leaf_524d90::get(unsigned int a1, unsigned int a2) { return ((Target_524d90*)(this))->target((unsigned int)(a1), (unsigned int)(a2)); }
