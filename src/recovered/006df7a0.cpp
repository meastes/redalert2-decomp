extern "C" void __cdecl release_6df7a0(void*);
class Leaf_6df7a0 { public: void cleanup();void* get(unsigned int flags); };
void* Leaf_6df7a0::get(unsigned int flags) { cleanup(); if (flags & 1) release_6df7a0(this); return this; }
