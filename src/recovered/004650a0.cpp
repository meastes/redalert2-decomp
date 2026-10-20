extern "C" char fixedA_004650a0[]; extern "C" char fixedB_004650a0[];
extern "C" int __cdecl compare_004650a0(const char*,const char*);
extern "C" int count_004650a0; extern "C" unsigned char** items_004650a0;
extern "C" void* __cdecl storage_004650a0(unsigned int);
class Entry_004650a0 { public: void* finish(const char*); };
extern "C" void* __fastcall recover_004650a0(const char* name) {
 if(!compare_004650a0(fixedA_004650a0,name)) return 0;
 if(!compare_004650a0(fixedB_004650a0,name)) return 0;
 for(int index=0;index<count_004650a0;++index) {
  if(!compare_004650a0((const char*)items_004650a0[index]+36,name)) return items_004650a0[index];
 }
 void* memory=storage_004650a0(0x2c8u);
 if(memory) return ((Entry_004650a0*)memory)->finish(name);
 return 0;
}
