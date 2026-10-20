extern "C" void __cdecl release_41fbe0(void*);
class Cleanup_41fbe0 { unsigned char pad0[4]; unsigned int* items; int count; unsigned char pad12[1]; unsigned char owns; public: void get(); };
void Cleanup_41fbe0::get() { unsigned int* pointer=items; if(pointer && owns) { release_41fbe0(pointer); items=0; } owns=0; count=0; }
