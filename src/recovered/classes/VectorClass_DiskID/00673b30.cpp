extern "C" void __cdecl release_673b30(void*);
class Cleanup_673b30 { unsigned char pad0[4]; unsigned int* items; int count; unsigned char pad12[1]; unsigned char owns; public: void get(); };
void Cleanup_673b30::get() { unsigned int* pointer=items; if(pointer && owns) { release_673b30(pointer); items=0; } owns=0; count=0; }
