extern "C" char fixedA_0045e0e0[]; extern "C" char fixedB_0045e0e0[];
extern "C" int __cdecl compare_0045e0e0(const char*,const char*);
extern "C" int count_0045e0e0; extern "C" unsigned char** items_0045e0e0;
extern "C" void* __cdecl storage_0045e0e0(unsigned int);
class Entry_0045e0e0 { public: void* finish(const char*); };
extern "C" void* __fastcall recover_0045e0e0(const char* name) {
 if(!compare_0045e0e0(fixedA_0045e0e0,name)) return 0;
 if(!compare_0045e0e0(fixedB_0045e0e0,name)) return 0;
 for(int index=0;index<count_0045e0e0;++index) {
  if(!compare_0045e0e0((const char*)items_0045e0e0[index]+36,name)) return items_0045e0e0[index];
 }
 void* memory=storage_0045e0e0(0x1418u);
 if(memory) return ((Entry_0045e0e0*)memory)->finish(name);
 return 0;
}
