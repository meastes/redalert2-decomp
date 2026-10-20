class Target_7730e0 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual unsigned int target(); };
class Leaf_7730e0 { public: unsigned int get(unsigned int a1, unsigned int a2, unsigned int a3, unsigned int a4); };
unsigned int Leaf_7730e0::get(unsigned int a1, unsigned int a2, unsigned int a3, unsigned int a4) { return ((Target_7730e0*)(this))->target(); }
