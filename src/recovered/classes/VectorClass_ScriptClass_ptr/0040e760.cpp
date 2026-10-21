extern "C" void __cdecl release_40e760(void*);
class Cleanup_40e760 { unsigned char pad0[4]; unsigned int* items; int count; unsigned char pad12[1]; unsigned char owns; public: void get(); };
void Cleanup_40e760::get() { unsigned int* pointer=items; if(pointer && owns) { release_40e760(pointer); items=0; } owns=0; count=0; }
