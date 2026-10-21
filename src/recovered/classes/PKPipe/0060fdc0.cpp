class Target_60fdc0 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual unsigned int target(unsigned int p0); };
class Leaf_60fdc0 { public: unsigned int get(unsigned int a1); };
unsigned int Leaf_60fdc0::get(unsigned int a1) { return ((Target_60fdc0*)(this))->target((unsigned int)(a1)); }
