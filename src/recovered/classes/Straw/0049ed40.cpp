extern "C" void __cdecl release_49ed40(void*);
class Leaf_49ed40 { public: void cleanup();void* get(unsigned int flags); };
void* Leaf_49ed40::get(unsigned int flags) { cleanup(); if (flags & 1) release_49ed40(this); return this; }
