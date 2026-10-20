extern "C" void __cdecl release_6ebef0(void*);
class Leaf_6ebef0 { public: void cleanup();void* get(unsigned int flags); };
void* Leaf_6ebef0::get(unsigned int flags) { cleanup(); if (flags & 1) release_6ebef0(this); return this; }
