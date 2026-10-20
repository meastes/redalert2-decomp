extern "C" char fixedA_00621d50[]; extern "C" char fixedB_00621d50[];
extern "C" int __cdecl compare_00621d50(const char*,const char*);
extern "C" int count_00621d50; extern "C" unsigned char** items_00621d50;
extern "C" void* __cdecl storage_00621d50(unsigned int);
class Entry_00621d50 { public: void* finish(const char*); };
extern "C" void* __fastcall recover_00621d50(const char* name) {
 if(!compare_00621d50(fixedA_00621d50,name)) return 0;
 if(!compare_00621d50(fixedB_00621d50,name)) return 0;
 for(int index=0;index<count_00621d50;++index) {
  if(!compare_00621d50((const char*)items_00621d50[index]+36,name)) return items_00621d50[index];
 }
 void* memory=storage_00621d50(0x2e8u);
 if(memory) return ((Entry_00621d50*)memory)->finish(name);
 return 0;
}
