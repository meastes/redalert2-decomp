class Target_469fe0 { public: unsigned int target(unsigned int p0, unsigned int p1, unsigned int p2); };extern "C" unsigned int global_469fe0_ab6efc;
class Leaf_469fe0 { public: unsigned int get(unsigned int a1, unsigned int a2, unsigned int a3); };
unsigned int Leaf_469fe0::get(unsigned int a1, unsigned int a2, unsigned int a3) { return ((Target_469fe0*)(this))->target((unsigned int)(a1), (unsigned int)(a2), (unsigned int)(*(unsigned int*)((unsigned int)(*(unsigned int*)((unsigned int)(global_469fe0_ab6efc) + (unsigned int)(a3)*4)) + 0x304))); }
