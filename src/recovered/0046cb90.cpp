extern "C" void __cdecl release_46cb90(void*);
class Leaf_46cb90 { public: void cleanup();void* get(unsigned int flags); };
void* Leaf_46cb90::get(unsigned int flags) { cleanup(); if (flags & 1) release_46cb90(this); return this; }
