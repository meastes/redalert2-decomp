extern "C" void __cdecl release_42cfb0(void*);
class Cleanup_42cfb0 { unsigned char pad0[4]; unsigned int* items; int count; unsigned char pad12[1]; unsigned char owns; public: void get(); };
void Cleanup_42cfb0::get() { unsigned int* pointer=items; if(pointer && owns) { release_42cfb0(pointer); items=0; } owns=0; count=0; }
