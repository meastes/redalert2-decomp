extern "C" void __cdecl release_69ecd0(void*);
class Leaf_69ecd0 { public: void cleanup();void* get(unsigned int flags); };
void* Leaf_69ecd0::get(unsigned int flags) { cleanup(); if (flags & 1) release_69ecd0(this); return this; }
