extern "C" void __cdecl release_68ae30(void*);
class Cleanup_68ae30 { unsigned char pad0[4]; unsigned int* items; int count; unsigned char pad12[1]; unsigned char owns; public: void get(); };
void Cleanup_68ae30::get() { unsigned int* pointer=items; if(pointer && owns) { release_68ae30(pointer); items=0; } owns=0; count=0; }
