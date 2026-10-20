extern "C" void __cdecl release_453fc0(void*);
class Cleanup_453fc0 { unsigned char pad0[4]; unsigned int* items; int count; unsigned char pad12[1]; unsigned char owns; public: void get(); };
void Cleanup_453fc0::get() { unsigned int* pointer=items; if(pointer && owns) { release_453fc0(pointer); items=0; } owns=0; count=0; }
