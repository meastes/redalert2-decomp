extern "C" char fixedA_004264a0[]; extern "C" char fixedB_004264a0[];
extern "C" int __cdecl compare_004264a0(const char*,const char*);
extern "C" int count_004264a0; extern "C" unsigned char** items_004264a0;
extern "C" void* __cdecl storage_004264a0(unsigned int);
class Entry_004264a0 { public: void* finish(const char*); };
extern "C" void* __fastcall recover_004264a0(const char* name) {
 if(!compare_004264a0(fixedA_004264a0,name)) return 0;
 if(!compare_004264a0(fixedB_004264a0,name)) return 0;
 for(int index=0;index<count_004264a0;++index) {
  if(!compare_004264a0((const char*)items_004264a0[index]+36,name)) return items_004264a0[index];
 }
 void* memory=storage_004264a0(0x330u);
 if(memory) return ((Entry_004264a0*)memory)->finish(name);
 return 0;
}
