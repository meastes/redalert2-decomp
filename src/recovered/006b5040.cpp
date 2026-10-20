extern "C" void __cdecl release_6b5040(void*);
class Cleanup_6b5040 { unsigned char pad0[4]; unsigned int* items; int count; unsigned char pad12[1]; unsigned char owns; public: void get(); };
void Cleanup_6b5040::get() { unsigned int* pointer=items; if(pointer && owns) { release_6b5040(pointer); items=0; } owns=0; count=0; }
