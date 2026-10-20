extern "C" char fixedA_0050aed0[]; extern "C" char fixedB_0050aed0[];
extern "C" int __cdecl compare_0050aed0(const char*,const char*);
extern "C" int count_0050aed0; extern "C" unsigned char** items_0050aed0;
extern "C" void* __cdecl storage_0050aed0(unsigned int);
class Entry_0050aed0 { public: void* finish(const char*); };
extern "C" void* __fastcall recover_0050aed0(const char* name) {
 if(!compare_0050aed0(fixedA_0050aed0,name)) return 0;
 if(!compare_0050aed0(fixedB_0050aed0,name)) return 0;
 for(int index=0;index<count_0050aed0;++index) {
  if(!compare_0050aed0((const char*)items_0050aed0[index]+36,name)) return items_0050aed0[index];
 }
 void* memory=storage_0050aed0(0xc18u);
 if(memory) return ((Entry_0050aed0*)memory)->finish(name);
 return 0;
}
