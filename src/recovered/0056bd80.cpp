extern "C" void __cdecl release_56bd80(void*);
class Cleanup_56bd80 { unsigned char pad0[4]; unsigned int* items; int count; unsigned char pad12[1]; unsigned char owns; public: void get(); };
void Cleanup_56bd80::get() { unsigned int* pointer=items; if(pointer && owns) { release_56bd80(pointer); items=0; } owns=0; count=0; }
