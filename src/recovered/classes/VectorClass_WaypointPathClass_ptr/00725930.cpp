extern "C" void __cdecl release_725930(void*);
class Cleanup_725930 { unsigned char pad0[4]; unsigned int* items; int count; unsigned char pad12[1]; unsigned char owns; public: void get(); };
void Cleanup_725930::get() { unsigned int* pointer=items; if(pointer && owns) { release_725930(pointer); items=0; } owns=0; count=0; }
