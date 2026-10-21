extern "C" void __cdecl release_49edb0(void*);
class Leaf_49edb0 { public: void cleanup();void* get(unsigned int flags); };
void* Leaf_49edb0::get(unsigned int flags) { cleanup(); if (flags & 1) release_49edb0(this); return this; }
