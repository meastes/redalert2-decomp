extern "C" char fixedA_00620df0[]; extern "C" char fixedB_00620df0[];
extern "C" int __cdecl compare_00620df0(const char*,const char*);
extern "C" int count_00620df0; extern "C" unsigned char** items_00620df0;
extern "C" void* __cdecl storage_00620df0(unsigned int);
class Entry_00620df0 { public: void* finish(const char*); };
extern "C" void* __fastcall recover_00620df0(const char* name) {
 if(!compare_00620df0(fixedA_00620df0,name)) return 0;
 if(!compare_00620df0(fixedB_00620df0,name)) return 0;
 for(int index=0;index<count_00620df0;++index) {
  if(!compare_00620df0((const char*)items_00620df0[index]+36,name)) return items_00620df0[index];
 }
 void* memory=storage_00620df0(0x2e0u);
 if(memory) return ((Entry_00620df0*)memory)->finish(name);
 return 0;
}
