extern "C" char fixedA_006b6fb0[]; extern "C" char fixedB_006b6fb0[];
extern "C" int __cdecl compare_006b6fb0(const char*,const char*);
extern "C" int count_006b6fb0; extern "C" unsigned char** items_006b6fb0;
extern "C" void* __cdecl storage_006b6fb0(unsigned int);
class Entry_006b6fb0 { public: void* finish(const char*); };
extern "C" void* __fastcall recover_006b6fb0(const char* name) {
 if(!compare_006b6fb0(fixedA_006b6fb0,name)) return 0;
 if(!compare_006b6fb0(fixedB_006b6fb0,name)) return 0;
 for(int index=0;index<count_006b6fb0;++index) {
  if(!compare_006b6fb0((const char*)items_006b6fb0[index]+36,name)) return items_006b6fb0[index];
 }
 void* memory=storage_006b6fb0(0xd4u);
 if(memory) return ((Entry_006b6fb0*)memory)->finish(name);
 return 0;
}
