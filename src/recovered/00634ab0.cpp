extern "C" void __cdecl release_634ab0(void*);
class Leaf_634ab0 { public: void cleanup();void* get(unsigned int flags); };
void* Leaf_634ab0::get(unsigned int flags) { cleanup(); if (flags & 1) release_634ab0(this); return this; }
