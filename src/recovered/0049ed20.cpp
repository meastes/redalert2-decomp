extern "C" void __cdecl release_49ed20(void*);
class Leaf_49ed20 { public: void cleanup();void* get(unsigned int flags); };
void* Leaf_49ed20::get(unsigned int flags) { cleanup(); if (flags & 1) release_49ed20(this); return this; }
