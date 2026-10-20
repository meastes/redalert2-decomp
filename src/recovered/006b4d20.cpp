extern "C" char fixedA_006b4d20[]; extern "C" char fixedB_006b4d20[];
extern "C" int __cdecl compare_006b4d20(const char*,const char*);
extern "C" int count_006b4d20; extern "C" unsigned char** items_006b4d20;
extern "C" void* __cdecl storage_006b4d20(unsigned int);
class Entry_006b4d20 { public: void* finish(const char*); };
extern "C" void* __fastcall recover_006b4d20(const char* name) {
 if(!compare_006b4d20(fixedA_006b4d20,name)) return 0;
 if(!compare_006b4d20(fixedB_006b4d20,name)) return 0;
 for(int index=0;index<count_006b4d20;++index) {
  if(!compare_006b4d20((const char*)items_006b4d20[index]+36,name)) return items_006b4d20[index];
 }
 void* memory=storage_006b4d20(0xa4u);
 if(memory) return ((Entry_006b4d20*)memory)->finish(name);
 return 0;
}
