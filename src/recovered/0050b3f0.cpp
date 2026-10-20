extern "C" void __cdecl release_50b3f0(void*);
class Cleanup_50b3f0 { unsigned char pad0[4]; unsigned int* items; int count; unsigned char pad12[1]; unsigned char owns; public: void get(); };
void Cleanup_50b3f0::get() { unsigned int* pointer=items; if(pointer && owns) { release_50b3f0(pointer); items=0; } owns=0; count=0; }
