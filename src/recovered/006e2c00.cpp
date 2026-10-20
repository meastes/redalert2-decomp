extern "C" void __cdecl release_6e2c00(void*);
class Cleanup_6e2c00 { unsigned char pad0[4]; unsigned int* items; int count; unsigned char pad12[1]; unsigned char owns; public: void get(); };
void Cleanup_6e2c00::get() { unsigned int* pointer=items; if(pointer && owns) { release_6e2c00(pointer); items=0; } owns=0; count=0; }
