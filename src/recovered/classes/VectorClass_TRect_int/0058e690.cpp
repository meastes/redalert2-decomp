extern "C" void __cdecl release_58e690(void*);
class Cleanup_58e690 { unsigned char pad0[4]; unsigned int* items; int count; unsigned char pad12[1]; unsigned char owns; public: void get(); };
void Cleanup_58e690::get() { unsigned int* pointer=items; if(pointer && owns) { release_58e690(pointer); items=0; } owns=0; count=0; }
