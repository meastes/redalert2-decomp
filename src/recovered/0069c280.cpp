extern "C" void __cdecl release_69c280(void*);
class Cleanup_69c280 { unsigned char pad0[4]; unsigned int* items; int count; unsigned char pad12[1]; unsigned char owns; public: void get(); };
void Cleanup_69c280::get() { unsigned int* pointer=items; if(pointer && owns) { release_69c280(pointer); items=0; } owns=0; count=0; }
