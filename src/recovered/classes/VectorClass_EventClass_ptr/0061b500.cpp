extern "C" void __cdecl release_61b500(void*);
class Cleanup_61b500 { unsigned char pad0[4]; unsigned int* items; int count; unsigned char pad12[1]; unsigned char owns; public: void get(); };
void Cleanup_61b500::get() { unsigned int* pointer=items; if(pointer && owns) { release_61b500(pointer); items=0; } owns=0; count=0; }
