extern "C" void __cdecl release_45ef30(void*);
class Cleanup_45ef30 { unsigned char pad0[4]; unsigned int* items; int count; unsigned char pad12[1]; unsigned char owns; public: void get(); };
void Cleanup_45ef30::get() { unsigned int* pointer=items; if(pointer && owns) { release_45ef30(pointer); items=0; } owns=0; count=0; }
