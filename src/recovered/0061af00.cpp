extern "C" void __cdecl release_61af00(void*);
class Cleanup_61af00 { unsigned char pad0[4]; unsigned int* items; int count; unsigned char pad12[1]; unsigned char owns; public: void get(); };
void Cleanup_61af00::get() { unsigned int* pointer=items; if(pointer && owns) { release_61af00(pointer); items=0; } owns=0; count=0; }
