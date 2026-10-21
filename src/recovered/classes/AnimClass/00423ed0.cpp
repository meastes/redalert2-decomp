extern "C" void __cdecl release_423ed0(void*);
class Leaf_423ed0 { public: void cleanup();void* get(unsigned int flags); };
void* Leaf_423ed0::get(unsigned int flags) { cleanup(); if (flags & 1) release_423ed0(this); return this; }
