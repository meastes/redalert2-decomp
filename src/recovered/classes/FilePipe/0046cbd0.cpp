extern "C" void __cdecl release_46cbd0(void*);
class Leaf_46cbd0 { public: void cleanup();void* get(unsigned int flags); };
void* Leaf_46cbd0::get(unsigned int flags) { cleanup(); if (flags & 1) release_46cbd0(this); return this; }
