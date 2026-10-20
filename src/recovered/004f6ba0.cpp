extern "C" void __cdecl release_4f6ba0(void*);
class Leaf_4f6ba0 { public: void cleanup();void* get(unsigned int flags); };
void* Leaf_4f6ba0::get(unsigned int flags) { cleanup(); if (flags & 1) release_4f6ba0(this); return this; }
