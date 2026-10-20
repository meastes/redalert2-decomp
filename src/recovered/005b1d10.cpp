extern "C" void __cdecl release_5b1d10(void*);
class Cleanup_5b1d10 { unsigned char pad0[4]; unsigned int* items; int count; unsigned char pad12[1]; unsigned char owns; public: void get(); };
void Cleanup_5b1d10::get() { unsigned int* pointer=items; if(pointer && owns) { release_5b1d10(pointer); items=0; } owns=0; count=0; }
