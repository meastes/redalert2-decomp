extern "C" void __cdecl release_4d0cb0(void*);
class Leaf_4d0cb0 { public: void cleanup();void* get(unsigned int flags); };
void* Leaf_4d0cb0::get(unsigned int flags) { cleanup(); if (flags & 1) release_4d0cb0(this); return this; }
