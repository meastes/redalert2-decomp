extern "C" void __cdecl release_56a9d0(void*);
class Leaf_56a9d0 { public: void cleanup();void* get(unsigned int flags); };
void* Leaf_56a9d0::get(unsigned int flags) { cleanup(); if (flags & 1) release_56a9d0(this); return this; }
