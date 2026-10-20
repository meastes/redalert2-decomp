extern "C" char fixedA_006bfb10[]; extern "C" char fixedB_006bfb10[];
extern "C" int __cdecl compare_006bfb10(const char*,const char*);
extern "C" int count_006bfb10; extern "C" unsigned char** items_006bfb10;
extern "C" void* __cdecl storage_006bfb10(unsigned int);
class Entry_006bfb10 { public: void* finish(const char*); };
extern "C" void* __fastcall recover_006bfb10(const char* name) {
 if(!compare_006bfb10(fixedA_006bfb10,name)) return 0;
 if(!compare_006bfb10(fixedB_006bfb10,name)) return 0;
 for(int index=0;index<count_006bfb10;++index) {
  if(!compare_006bfb10((const char*)items_006bfb10[index]+36,name)) return items_006bfb10[index];
 }
 void* memory=storage_006bfb10(0xf0u);
 if(memory) return ((Entry_006bfb10*)memory)->finish(name);
 return 0;
}
