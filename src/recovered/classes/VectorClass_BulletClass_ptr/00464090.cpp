extern "C" void __cdecl release_464090(void*);
class Cleanup_464090 { unsigned char pad0[4]; unsigned int* items; int count; unsigned char pad12[1]; unsigned char owns; public: void get(); };
void Cleanup_464090::get() { unsigned int* pointer=items; if(pointer && owns) { release_464090(pointer); items=0; } owns=0; count=0; }
