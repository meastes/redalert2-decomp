extern "C" void __cdecl release_61b800(void*);
class Cleanup_61b800 { unsigned char pad0[4]; unsigned int* items; int count; unsigned char pad12[1]; unsigned char owns; public: void get(); };
void Cleanup_61b800::get() { unsigned int* pointer=items; if(pointer && owns) { release_61b800(pointer); items=0; } owns=0; count=0; }
