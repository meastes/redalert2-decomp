struct Object_658840 { unsigned int* slots; };
struct Collection_658840 { unsigned int reserved0; Object_658840** items; unsigned int reserved8; unsigned int reserved12; int count; };
typedef int (__stdcall *CountCall_658840)(Object_658840*,int*,unsigned int,unsigned int);
typedef int (__stdcall *QueryCall_658840)(Object_658840*,const unsigned char*,Object_658840**);
typedef int (__stdcall *LastCall_658840)(Object_658840*);
extern "C" unsigned char literal_658840[];
extern "C" int (__stdcall *import_658840)(Object_658840*,Object_658840*);
extern "C" int __fastcall recover_658840(Object_658840* first,Collection_658840* collection) {
 int count=collection->count;
 int status=((CountCall_658840)first->slots[4])(first,&count,4,0);
 if(status<0) return status;
 for(int index=0;index<count;++index) {
  Object_658840** items=collection->items;
  Object_658840* found=0;
  Object_658840* element=items[index];
  status=((QueryCall_658840)element->slots[0])(element,literal_658840,&found);
  if(status<0) return status;
  status=import_658840(found,first);
  if(status<0) return status;
  status=((LastCall_658840)found->slots[2])(found);
  if(status<0) return status;
 }
 return 0;
}
