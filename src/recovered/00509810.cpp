extern "C" void __cdecl release_509810(void*);
class Leaf_509810 { public: void cleanup();void* get(unsigned int flags); };
void* Leaf_509810::get(unsigned int flags) { cleanup(); if (flags & 1) release_509810(this); return this; }
