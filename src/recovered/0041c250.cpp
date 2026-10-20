extern "C" char fixedA_0041c250[]; extern "C" char fixedB_0041c250[];
extern "C" int __cdecl compare_0041c250(const char*,const char*);
extern "C" int count_0041c250; extern "C" unsigned char** items_0041c250;
extern "C" void* __cdecl storage_0041c250(unsigned int);
class Entry_0041c250 { public: void* finish(const char*); };
extern "C" void* __fastcall recover_0041c250(const char* name) {
 if(!compare_0041c250(fixedA_0041c250,name)) return 0;
 if(!compare_0041c250(fixedB_0041c250,name)) return 0;
 for(int index=0;index<count_0041c250;++index) {
  if(!compare_0041c250((const char*)items_0041c250[index]+36,name)) return items_0041c250[index];
 }
 void* memory=storage_0041c250(0xba8u);
 if(memory) return ((Entry_0041c250*)memory)->finish(name);
 return 0;
}
