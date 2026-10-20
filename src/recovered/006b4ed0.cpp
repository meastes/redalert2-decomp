extern "C" void __cdecl release_6b4ed0(void*);
class Leaf_6b4ed0 { public: void cleanup();void* get(unsigned int flags); };
void* Leaf_6b4ed0::get(unsigned int flags) { cleanup(); if (flags & 1) release_6b4ed0(this); return this; }
