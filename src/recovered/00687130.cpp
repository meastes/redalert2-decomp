extern "C" void __cdecl release_687130(void*);
class Cleanup_687130 { unsigned char pad0[4]; unsigned int* items; int count; unsigned char pad12[1]; unsigned char owns; public: void get(); };
void Cleanup_687130::get() { unsigned int* pointer=items; if(pointer && owns) { release_687130(pointer); items=0; } owns=0; count=0; }
