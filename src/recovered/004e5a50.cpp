class Target_4e5a50 { public: unsigned int target(unsigned int p0, unsigned int p1); };extern "C" unsigned int global_4e5a50_a3229c;
class Leaf_4e5a50 { public: unsigned int get(unsigned int a1, unsigned int a2); };
unsigned int Leaf_4e5a50::get(unsigned int a1, unsigned int a2) { return ((Target_4e5a50*)(this))->target((unsigned int)(*(unsigned int*)((unsigned int)(global_4e5a50_a3229c) + (unsigned int)(a1)*4)), (unsigned int)(a2)); }
