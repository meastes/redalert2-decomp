extern "C" void __cdecl release_773710(void*);
class Leaf_773710 { public: void cleanup();void* get(unsigned int flags); };
void* Leaf_773710::get(unsigned int flags) { cleanup(); if (flags & 1) release_773710(this); return this; }
