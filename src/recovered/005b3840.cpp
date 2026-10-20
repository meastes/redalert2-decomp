extern "C" void __cdecl release_5b3840(void*);
class Leaf_5b3840 { public: void cleanup();void* get(unsigned int flags); };
void* Leaf_5b3840::get(unsigned int flags) { cleanup(); if (flags & 1) release_5b3840(this); return this; }
