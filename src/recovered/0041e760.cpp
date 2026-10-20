extern "C" void __cdecl release_41e760(void*);
class Cleanup_41e760 { unsigned char pad0[4]; unsigned int* items; int count; unsigned char pad12[1]; unsigned char owns; public: void get(); };
void Cleanup_41e760::get() { unsigned int* pointer=items; if(pointer && owns) { release_41e760(pointer); items=0; } owns=0; count=0; }
