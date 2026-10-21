extern "C" void __cdecl release_56c590(void*);
class Cleanup_56c590 { unsigned char pad0[4]; unsigned int* items; int count; unsigned char pad12[1]; unsigned char owns; public: void get(); };
void Cleanup_56c590::get() { unsigned int* pointer=items; if(pointer && owns) { release_56c590(pointer); items=0; } owns=0; count=0; }
