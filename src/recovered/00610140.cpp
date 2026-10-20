class Target_610140 { public: virtual void v0(); virtual unsigned int target(unsigned int p0); };
class Leaf_610140 { public: unsigned int get(unsigned int a1); };
unsigned int Leaf_610140::get(unsigned int a1) { return ((Target_610140*)(this))->target((unsigned int)(a1)); }
