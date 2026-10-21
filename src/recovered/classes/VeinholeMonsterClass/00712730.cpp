extern "C" void __cdecl release_712730(void*);
class Leaf_712730 { public: void cleanup();void* get(unsigned int flags); };
void* Leaf_712730::get(unsigned int flags) { cleanup(); if (flags & 1) release_712730(this); return this; }
