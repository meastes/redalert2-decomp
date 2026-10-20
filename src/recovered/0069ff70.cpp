extern "C" void __cdecl release_69ff70(void*);
class Cleanup_69ff70 { unsigned char pad0[4]; unsigned int* items; int count; unsigned char pad12[1]; unsigned char owns; public: void get(); };
void Cleanup_69ff70::get() { unsigned int* pointer=items; if(pointer && owns) { release_69ff70(pointer); items=0; } owns=0; count=0; }
