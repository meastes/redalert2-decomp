struct Object_658940 { unsigned int* slots; };
struct Collection_658940 { unsigned int reserved0; Object_658940** items; unsigned int reserved8; unsigned int reserved12; int count; };
typedef int (__stdcall *CountCall_658940)(Object_658940*,int*,unsigned int,unsigned int);
typedef int (__stdcall *QueryCall_658940)(Object_658940*,const unsigned char*,Object_658940**);
typedef int (__stdcall *LastCall_658940)(Object_658940*);
extern "C" unsigned char literal_658940[];
extern "C" int (__stdcall *import_658940)(Object_658940*,Object_658940*);
extern "C" int __fastcall recover_658940(Object_658940* first,Collection_658940* collection) {
 int count=collection->count;
 int status=((CountCall_658940)first->slots[4])(first,&count,4,0);
 if(status<0) return status;
 for(int index=0;index<count;++index) {
  Object_658940** items=collection->items;
  Object_658940* found=0;
  Object_658940* element=items[index];
  status=((QueryCall_658940)element->slots[0])(element,literal_658940,&found);
  if(status<0) return status;
  status=import_658940(found,first);
  if(status<0) return status;
  status=((LastCall_658940)found->slots[2])(found);
  if(status<0) return status;
 }
 return 0;
}
