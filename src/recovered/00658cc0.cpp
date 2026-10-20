struct Object_658cc0 { unsigned int* slots; };
struct Collection_658cc0 { unsigned int reserved0; Object_658cc0** items; unsigned int reserved8; unsigned int reserved12; int count; };
typedef int (__stdcall *CountCall_658cc0)(Object_658cc0*,int*,unsigned int,unsigned int);
typedef int (__stdcall *QueryCall_658cc0)(Object_658cc0*,const unsigned char*,Object_658cc0**);
typedef int (__stdcall *LastCall_658cc0)(Object_658cc0*);
extern "C" unsigned char literal_658cc0[];
extern "C" int (__stdcall *import_658cc0)(Object_658cc0*,Object_658cc0*);
extern "C" int __fastcall recover_658cc0(Object_658cc0* first,Collection_658cc0* collection) {
 int count=collection->count;
 int status=((CountCall_658cc0)first->slots[4])(first,&count,4,0);
 if(status<0) return status;
 for(int index=0;index<count;++index) {
  Object_658cc0** items=collection->items;
  Object_658cc0* found=0;
  Object_658cc0* element=items[index];
  status=((QueryCall_658cc0)element->slots[0])(element,literal_658cc0,&found);
  if(status<0) return status;
  status=import_658cc0(found,first);
  if(status<0) return status;
  status=((LastCall_658cc0)found->slots[2])(found);
  if(status<0) return status;
 }
 return 0;
}
