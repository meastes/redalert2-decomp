extern "C" char fixedA_004fa350[]; extern "C" char fixedB_004fa350[];
extern "C" int __cdecl compare_004fa350(const char*,const char*);
extern "C" int count_004fa350; extern "C" unsigned char** items_004fa350;
extern "C" void* __cdecl storage_004fa350(unsigned int);
class Entry_004fa350 { public: void* finish(const char*); };
extern "C" void* __fastcall recover_004fa350(const char* name) {
 if(!compare_004fa350(fixedA_004fa350,name)) return 0;
 if(!compare_004fa350(fixedB_004fa350,name)) return 0;
 for(int index=0;index<count_004fa350;++index) {
  if(!compare_004fa350((const char*)items_004fa350[index]+36,name)) return items_004fa350[index];
 }
 void* memory=storage_004fa350(0x1b0u);
 if(memory) return ((Entry_004fa350*)memory)->finish(name);
 return 0;
}
