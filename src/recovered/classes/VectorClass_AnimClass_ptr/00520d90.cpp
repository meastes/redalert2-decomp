extern "C" void __cdecl release_520d90(void*);
class Cleanup_520d90 { unsigned char pad0[4]; unsigned int* items; int count; unsigned char pad12[1]; unsigned char owns; public: void get(); };
void Cleanup_520d90::get() { unsigned int* pointer=items; if(pointer && owns) { release_520d90(pointer); items=0; } owns=0; count=0; }
