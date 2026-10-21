class Target_638400 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual unsigned int target(unsigned int p0); };
class Leaf_638400 { public: unsigned int get(unsigned int a1, unsigned int a2); };
unsigned int Leaf_638400::get(unsigned int a1, unsigned int a2) { return ((Target_638400*)(this))->target((unsigned int)(a2)); }
