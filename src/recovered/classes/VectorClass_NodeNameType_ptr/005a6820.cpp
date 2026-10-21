extern "C" void __cdecl release_5a6820(void*);
class Cleanup_5a6820 { unsigned char pad0[4]; unsigned int* items; int count; unsigned char pad12[1]; unsigned char owns; public: void get(); };
void Cleanup_5a6820::get() { unsigned int* pointer=items; if(pointer && owns) { release_5a6820(pointer); items=0; } owns=0; count=0; }
