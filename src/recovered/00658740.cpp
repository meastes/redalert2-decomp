struct Object_658740 { unsigned int* slots; };
struct Collection_658740 { unsigned int reserved0; Object_658740** items; unsigned int reserved8; unsigned int reserved12; int count; };
typedef int (__stdcall *CountCall_658740)(Object_658740*,int*,unsigned int,unsigned int);
typedef int (__stdcall *QueryCall_658740)(Object_658740*,const unsigned char*,Object_658740**);
typedef int (__stdcall *LastCall_658740)(Object_658740*);
extern "C" unsigned char literal_658740[];
extern "C" int (__stdcall *import_658740)(Object_658740*,Object_658740*);
extern "C" int __fastcall recover_658740(Object_658740* first,Collection_658740* collection) {
 int count=collection->count;
 int status=((CountCall_658740)first->slots[4])(first,&count,4,0);
 if(status<0) return status;
 for(int index=0;index<count;++index) {
  Object_658740** items=collection->items;
  Object_658740* found=0;
  Object_658740* element=items[index];
  status=((QueryCall_658740)element->slots[0])(element,literal_658740,&found);
  if(status<0) return status;
  status=import_658740(found,first);
  if(status<0) return status;
  status=((LastCall_658740)found->slots[2])(found);
  if(status<0) return status;
 }
 return 0;
}
