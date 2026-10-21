extern "C" void __cdecl release_714e80(void*);
class Cleanup_714e80 { unsigned char pad0[4]; unsigned int* items; int count; unsigned char pad12[1]; unsigned char owns; public: void get(); };
void Cleanup_714e80::get() { unsigned int* pointer=items; if(pointer && owns) { release_714e80(pointer); items=0; } owns=0; count=0; }
