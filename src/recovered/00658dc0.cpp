struct Object_658dc0 { unsigned int* slots; };
struct Collection_658dc0 { unsigned int reserved0; Object_658dc0** items; unsigned int reserved8; unsigned int reserved12; int count; };
typedef int (__stdcall *CountCall_658dc0)(Object_658dc0*,int*,unsigned int,unsigned int);
typedef int (__stdcall *QueryCall_658dc0)(Object_658dc0*,const unsigned char*,Object_658dc0**);
typedef int (__stdcall *LastCall_658dc0)(Object_658dc0*);
extern "C" unsigned char literal_658dc0[];
extern "C" int (__stdcall *import_658dc0)(Object_658dc0*,Object_658dc0*);
extern "C" int __fastcall recover_658dc0(Object_658dc0* first,Collection_658dc0* collection) {
 int count=collection->count;
 int status=((CountCall_658dc0)first->slots[4])(first,&count,4,0);
 if(status<0) return status;
 for(int index=0;index<count;++index) {
  Object_658dc0** items=collection->items;
  Object_658dc0* found=0;
  Object_658dc0* element=items[index];
  status=((QueryCall_658dc0)element->slots[0])(element,literal_658dc0,&found);
  if(status<0) return status;
  status=import_658dc0(found,first);
  if(status<0) return status;
  status=((LastCall_658dc0)found->slots[2])(found);
  if(status<0) return status;
 }
 return 0;
}
