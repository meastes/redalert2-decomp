extern "C" void __cdecl release_468560(void*);
class Cleanup_468560 { unsigned char pad0[4]; unsigned int* items; int count; unsigned char pad12[1]; unsigned char owns; public: void get(); };
void Cleanup_468560::get() { unsigned int* pointer=items; if(pointer && owns) { release_468560(pointer); items=0; } owns=0; count=0; }
