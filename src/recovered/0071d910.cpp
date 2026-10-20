extern "C" void __cdecl release_71d910(void*);
class Cleanup_71d910 { unsigned char pad0[4]; unsigned int* items; int count; unsigned char pad12[1]; unsigned char owns; public: void get(); };
void Cleanup_71d910::get() { unsigned int* pointer=items; if(pointer && owns) { release_71d910(pointer); items=0; } owns=0; count=0; }
