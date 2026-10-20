extern "C" void __cdecl release_716b70(void*);
class Cleanup_716b70 { unsigned char pad0[4]; unsigned int* items; int count; unsigned char pad12[1]; unsigned char owns; public: void get(); };
void Cleanup_716b70::get() { unsigned int* pointer=items; if(pointer && owns) { release_716b70(pointer); items=0; } owns=0; count=0; }
