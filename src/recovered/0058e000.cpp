extern "C" void __cdecl release_58e000(void*);
class Cleanup_58e000 { unsigned char pad0[4]; unsigned int* items; int count; unsigned char pad12[1]; unsigned char owns; public: void get(); };
void Cleanup_58e000::get() { unsigned int* pointer=items; if(pointer && owns) { release_58e000(pointer); items=0; } owns=0; count=0; }
