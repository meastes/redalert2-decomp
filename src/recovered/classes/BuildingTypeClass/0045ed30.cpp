extern "C" void __cdecl release_45ed30(void*);
class Leaf_45ed30 { public: void cleanup();void* get(unsigned int flags); };
void* Leaf_45ed30::get(unsigned int flags) { cleanup(); if (flags & 1) release_45ed30(this); return this; }
