class Target_414000 { public: unsigned int target(unsigned int p0); };
class Leaf_414000 { public: unsigned int get(unsigned int a1); };
unsigned int Leaf_414000::get(unsigned int a1) { return ((Target_414000*)(this))->target((unsigned int)(a1)); }
