extern "C" void __cdecl release_454220(void*);
class Cleanup_454220 { unsigned char pad0[4]; unsigned int* items; int count; unsigned char pad12[1]; unsigned char owns; public: void get(); };
void Cleanup_454220::get() { unsigned int* pointer=items; if(pointer && owns) { release_454220(pointer); items=0; } owns=0; count=0; }
