extern "C" void __cdecl release_6539b0(void*);
class Cleanup_6539b0 { unsigned char pad0[4]; unsigned int* items; int count; unsigned char pad12[1]; unsigned char owns; public: void get(); };
void Cleanup_6539b0::get() { unsigned int* pointer=items; if(pointer && owns) { release_6539b0(pointer); items=0; } owns=0; count=0; }
