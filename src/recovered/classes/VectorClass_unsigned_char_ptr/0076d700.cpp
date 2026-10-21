extern "C" void __cdecl release_76d700(void*);
class Cleanup_76d700 { unsigned char pad0[4]; unsigned int* items; int count; unsigned char pad12[1]; unsigned char owns; public: void get(); };
void Cleanup_76d700::get() { unsigned int* pointer=items; if(pointer && owns) { release_76d700(pointer); items=0; } owns=0; count=0; }
