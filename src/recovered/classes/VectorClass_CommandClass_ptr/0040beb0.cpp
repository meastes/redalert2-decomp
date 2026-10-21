extern "C" void __cdecl release_40beb0(void*);
class Cleanup_40beb0 { unsigned char pad0[4]; unsigned int* items; int count; unsigned char pad12[1]; unsigned char owns; public: void get(); };
void Cleanup_40beb0::get() { unsigned int* pointer=items; if(pointer && owns) { release_40beb0(pointer); items=0; } owns=0; count=0; }
