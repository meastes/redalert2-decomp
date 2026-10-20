class Target_430800 { public: unsigned int target(unsigned int p0, unsigned int p1, unsigned int p2); };
class Leaf_430800 { public: unsigned int get(); };
unsigned int Leaf_430800::get() { return ((Target_430800*)(this))->target((unsigned int)(*(unsigned int*)((unsigned int)(this) + 0xc)), (unsigned int)(*(unsigned int*)((unsigned int)(this) + 0x10)), (unsigned int)(*(unsigned int*)((unsigned int)(this) + 0x14))); }
