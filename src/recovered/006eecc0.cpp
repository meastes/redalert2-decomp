extern "C" char fixedA_006eecc0[]; extern "C" char fixedB_006eecc0[];
extern "C" int __cdecl compare_006eecc0(const char*,const char*);
extern "C" int count_006eecc0; extern "C" unsigned char** items_006eecc0;
extern "C" void* __cdecl storage_006eecc0(unsigned int);
class Entry_006eecc0 { public: void* finish(const char*); };
extern "C" void* __fastcall recover_006eecc0(const char* name) {
 if(!compare_006eecc0(fixedA_006eecc0,name)) return 0;
 if(!compare_006eecc0(fixedB_006eecc0,name)) return 0;
 for(int index=0;index<count_006eecc0;++index) {
  if(!compare_006eecc0((const char*)items_006eecc0[index]+36,name)) return items_006eecc0[index];
 }
 void* memory=storage_006eecc0(0xb4u);
 if(memory) return ((Entry_006eecc0*)memory)->finish(name);
 return 0;
}
