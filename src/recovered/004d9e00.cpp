extern "C" void __cdecl release_4d9e00(void*);
class Cleanup_4d9e00 { unsigned char pad0[4]; unsigned int* items; int count; unsigned char pad12[1]; unsigned char owns; public: void get(); };
void Cleanup_4d9e00::get() { unsigned int* pointer=items; if(pointer && owns) { release_4d9e00(pointer); items=0; } owns=0; count=0; }
