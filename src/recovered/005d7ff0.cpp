extern "C" void __cdecl release_5d7ff0(void*);
class Leaf_5d7ff0 { public: void cleanup();void* get(unsigned int flags); };
void* Leaf_5d7ff0::get(unsigned int flags) { cleanup(); if (flags & 1) release_5d7ff0(this); return this; }
