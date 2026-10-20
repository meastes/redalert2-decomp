extern "C" void __cdecl release_6ec060(void*);
class Cleanup_6ec060 { unsigned char pad0[4]; unsigned int* items; int count; unsigned char pad12[1]; unsigned char owns; public: void get(); };
void Cleanup_6ec060::get() { unsigned int* pointer=items; if(pointer && owns) { release_6ec060(pointer); items=0; } owns=0; count=0; }
