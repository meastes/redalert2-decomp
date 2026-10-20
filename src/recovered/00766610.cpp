extern "C" void __cdecl release_766610(void*);
class Cleanup_766610 { unsigned char pad0[4]; unsigned int* items; int count; unsigned char pad12[1]; unsigned char owns; public: void get(); };
void Cleanup_766610::get() { unsigned int* pointer=items; if(pointer && owns) { release_766610(pointer); items=0; } owns=0; count=0; }
