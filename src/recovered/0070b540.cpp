extern "C" char fixedA_0070b540[]; extern "C" char fixedB_0070b540[];
extern "C" int __cdecl compare_0070b540(const char*,const char*);
extern "C" int count_0070b540; extern "C" unsigned char** items_0070b540;
extern "C" void* __cdecl storage_0070b540(unsigned int);
class Entry_0070b540 { public: void* finish(const char*); };
extern "C" void* __fastcall recover_0070b540(const char* name) {
 if(!compare_0070b540(fixedA_0070b540,name)) return 0;
 if(!compare_0070b540(fixedB_0070b540,name)) return 0;
 for(int index=0;index<count_0070b540;++index) {
  if(!compare_0070b540((const char*)items_0070b540[index]+36,name)) return items_0070b540[index];
 }
 void* memory=storage_0070b540(0xc10u);
 if(memory) return ((Entry_0070b540*)memory)->finish(name);
 return 0;
}
