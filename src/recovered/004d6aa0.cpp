extern "C" void __cdecl release_4d6aa0(void*);
class Cleanup_4d6aa0 { unsigned char pad0[4]; unsigned int* items; int count; unsigned char pad12[1]; unsigned char owns; public: void get(); };
void Cleanup_4d6aa0::get() { unsigned int* pointer=items; if(pointer && owns) { release_4d6aa0(pointer); items=0; } owns=0; count=0; }
