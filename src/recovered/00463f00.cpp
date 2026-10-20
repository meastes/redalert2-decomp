extern "C" void __cdecl release_463f00(void*);
class Leaf_463f00 { public: void cleanup();void* get(unsigned int flags); };
void* Leaf_463f00::get(unsigned int flags) { cleanup(); if (flags & 1) release_463f00(this); return this; }
