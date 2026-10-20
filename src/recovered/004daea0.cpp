extern "C" void __cdecl release_4daea0(void*);
class Cleanup_4daea0 { unsigned char pad0[4]; unsigned int* items; int count; unsigned char pad12[1]; unsigned char owns; public: void get(); };
void Cleanup_4daea0::get() { unsigned int* pointer=items; if(pointer && owns) { release_4daea0(pointer); items=0; } owns=0; count=0; }
