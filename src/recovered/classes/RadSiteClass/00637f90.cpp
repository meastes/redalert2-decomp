extern "C" void __cdecl release_637f90(void*);
class Leaf_637f90 { public: void cleanup();void* get(unsigned int flags); };
void* Leaf_637f90::get(unsigned int flags) { cleanup(); if (flags & 1) release_637f90(this); return this; }
