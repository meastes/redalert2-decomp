extern "C" char fixedA_0070ed80[]; extern "C" char fixedB_0070ed80[];
extern "C" int __cdecl compare_0070ed80(const char*,const char*);
extern "C" int count_0070ed80; extern "C" unsigned char** items_0070ed80;
extern "C" void* __cdecl storage_0070ed80(unsigned int);
class Entry_0070ed80 { public: void* finish(const char*); };
extern "C" void* __fastcall recover_0070ed80(const char* name) {
 if(!compare_0070ed80(fixedA_0070ed80,name)) return 0;
 if(!compare_0070ed80(fixedB_0070ed80,name)) return 0;
 for(int index=0;index<count_0070ed80;++index) {
  if(!compare_0070ed80((const char*)items_0070ed80[index]+36,name)) return items_0070ed80[index];
 }
 void* memory=storage_0070ed80(0x2d8u);
 if(memory) return ((Entry_0070ed80*)memory)->finish(name);
 return 0;
}
