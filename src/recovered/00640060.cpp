extern "C" void __cdecl release_640060(void*);
class Cleanup_640060 { unsigned char pad0[4]; unsigned int* items; int count; unsigned char pad12[1]; unsigned char owns; public: void get(); };
void Cleanup_640060::get() { unsigned int* pointer=items; if(pointer && owns) { release_640060(pointer); items=0; } owns=0; count=0; }
