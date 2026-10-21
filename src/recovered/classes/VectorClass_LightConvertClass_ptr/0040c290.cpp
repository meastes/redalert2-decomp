extern "C" void __cdecl release_40c290(void*);
class Cleanup_40c290 { unsigned char pad0[4]; unsigned int* items; int count; unsigned char pad12[1]; unsigned char owns; public: void get(); };
void Cleanup_40c290::get() { unsigned int* pointer=items; if(pointer && owns) { release_40c290(pointer); items=0; } owns=0; count=0; }
