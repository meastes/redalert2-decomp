extern "C" void __cdecl release_46cbb0(void*);
class Leaf_46cbb0 { public: void cleanup();void* get(unsigned int flags); };
void* Leaf_46cbb0::get(unsigned int flags) { cleanup(); if (flags & 1) release_46cbb0(this); return this; }
