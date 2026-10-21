extern "C" void __cdecl release_5de450(void*);
class Cleanup_5de450 { unsigned char pad0[4]; unsigned int* items; int count; unsigned char pad12[1]; unsigned char owns; public: void get(); };
void Cleanup_5de450::get() { unsigned int* pointer=items; if(pointer && owns) { release_5de450(pointer); items=0; } owns=0; count=0; }
