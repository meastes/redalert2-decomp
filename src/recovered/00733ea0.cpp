extern "C" char fixedA_00733ea0[]; extern "C" char fixedB_00733ea0[];
extern "C" int __cdecl compare_00733ea0(const char*,const char*);
extern "C" int count_00733ea0; extern "C" unsigned char** items_00733ea0;
extern "C" void* __cdecl storage_00733ea0(unsigned int);
class Entry_00733ea0 { public: void* finish(const char*); };
extern "C" void* __fastcall recover_00733ea0(const char* name) {
 if(!compare_00733ea0(fixedA_00733ea0,name)) return 0;
 if(!compare_00733ea0(fixedB_00733ea0,name)) return 0;
 for(int index=0;index<count_00733ea0;++index) {
  if(!compare_00733ea0((const char*)items_00733ea0[index]+36,name)) return items_00733ea0[index];
 }
 void* memory=storage_00733ea0(0x130u);
 if(memory) return ((Entry_00733ea0*)memory)->finish(name);
 return 0;
}
