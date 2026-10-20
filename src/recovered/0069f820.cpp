extern "C" char fixedA_0069f820[]; extern "C" char fixedB_0069f820[];
extern "C" int __cdecl compare_0069f820(const char*,const char*);
extern "C" int count_0069f820; extern "C" unsigned char** items_0069f820;
extern "C" void* __cdecl storage_0069f820(unsigned int);
class Entry_0069f820 { public: void* finish(const char*); };
extern "C" void* __fastcall recover_0069f820(const char* name) {
 if(!compare_0069f820(fixedA_0069f820,name)) return 0;
 if(!compare_0069f820(fixedB_0069f820,name)) return 0;
 for(int index=0;index<count_0069f820;++index) {
  if(!compare_0069f820((const char*)items_0069f820[index]+36,name)) return items_0069f820[index];
 }
 void* memory=storage_0069f820(0xecu);
 if(memory) return ((Entry_0069f820*)memory)->finish(name);
 return 0;
}
