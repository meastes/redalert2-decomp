extern "C" void __cdecl release_70a330(void*);
class Leaf_70a330 { public: void cleanup();void* get(unsigned int flags); };
void* Leaf_70a330::get(unsigned int flags) { cleanup(); if (flags & 1) release_70a330(this); return this; }
