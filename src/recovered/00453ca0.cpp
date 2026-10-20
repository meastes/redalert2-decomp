extern "C" void __cdecl release_453ca0(void*);
class Leaf_453ca0 { public: void cleanup();void* get(unsigned int flags); };
void* Leaf_453ca0::get(unsigned int flags) { cleanup(); if (flags & 1) release_453ca0(this); return this; }
