extern "C" char fixedA_00720f30[]; extern "C" char fixedB_00720f30[];
extern "C" int __cdecl compare_00720f30(const char*,const char*);
extern "C" int count_00720f30; extern "C" unsigned char** items_00720f30;
extern "C" void* __cdecl storage_00720f30(unsigned int);
class Entry_00720f30 { public: void* finish(const char*); };
extern "C" void* __fastcall recover_00720f30(const char* name) {
 if(!compare_00720f30(fixedA_00720f30,name)) return 0;
 if(!compare_00720f30(fixedB_00720f30,name)) return 0;
 for(int index=0;index<count_00720f30;++index) {
  if(!compare_00720f30((const char*)items_00720f30[index]+36,name)) return items_00720f30[index];
 }
 void* memory=storage_00720f30(0x178u);
 if(memory) return ((Entry_00720f30*)memory)->finish(name);
 return 0;
}
