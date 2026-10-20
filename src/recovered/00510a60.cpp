extern "C" void __cdecl release_510a60(void*);
class Leaf_510a60 { public: void cleanup();void* get(unsigned int flags); };
void* Leaf_510a60::get(unsigned int flags) { cleanup(); if (flags & 1) release_510a60(this); return this; }
