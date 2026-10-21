extern "C" void __cdecl release_60d030(void*);
class Leaf_60d030 { public: void cleanup();void* get(unsigned int flags); };
void* Leaf_60d030::get(unsigned int flags) { cleanup(); if (flags & 1) release_60d030(this); return this; }
