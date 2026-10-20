extern "C" void __cdecl release_6eaa10(void*);
class Cleanup_6eaa10 { unsigned char pad0[4]; unsigned int* items; int count; unsigned char pad12[1]; unsigned char owns; unsigned char pad14[2]; int capacity; public: void get(); };
void Cleanup_6eaa10::get() { unsigned int* pointer=items; capacity=0; if(pointer && owns) { release_6eaa10(pointer); items=0; } owns=0; count=0; }
