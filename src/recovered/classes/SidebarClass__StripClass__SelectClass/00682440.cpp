extern "C" void __cdecl release_682440(void*);
class Leaf_682440 { public: void cleanup();void* get(unsigned int flags); };
void* Leaf_682440::get(unsigned int flags) { cleanup(); if (flags & 1) release_682440(this); return this; }
