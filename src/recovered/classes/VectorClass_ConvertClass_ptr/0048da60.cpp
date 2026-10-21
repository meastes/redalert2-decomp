extern "C" void __cdecl release_48da60(void*);
class Cleanup_48da60 { unsigned char pad0[4]; unsigned int* items; int count; unsigned char pad12[1]; unsigned char owns; public: void get(); };
void Cleanup_48da60::get() { unsigned int* pointer=items; if(pointer && owns) { release_48da60(pointer); items=0; } owns=0; count=0; }
