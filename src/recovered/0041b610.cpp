extern "C" void __cdecl release_41b610(void*);
class Leaf_41b610 { public: void cleanup();void* get(unsigned int flags); };
void* Leaf_41b610::get(unsigned int flags) { cleanup(); if (flags & 1) release_41b610(this); return this; }
