extern "C" void __cdecl release_674160(void*);
class Cleanup_674160 { unsigned char pad0[4]; unsigned int* items; int count; unsigned char pad12[1]; unsigned char owns; public: void get(); };
void Cleanup_674160::get() { unsigned int* pointer=items; if(pointer && owns) { release_674160(pointer); items=0; } owns=0; count=0; }
