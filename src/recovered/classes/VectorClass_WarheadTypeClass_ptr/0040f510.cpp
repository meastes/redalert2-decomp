extern "C" void __cdecl release_40f510(void*);
class Cleanup_40f510 { unsigned char pad0[4]; unsigned int* items; int count; unsigned char pad12[1]; unsigned char owns; public: void get(); };
void Cleanup_40f510::get() { unsigned int* pointer=items; if(pointer && owns) { release_40f510(pointer); items=0; } owns=0; count=0; }
