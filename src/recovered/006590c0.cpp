struct Object_6590c0 { unsigned int* slots; };
struct Collection_6590c0 { unsigned int reserved0; Object_6590c0** items; unsigned int reserved8; unsigned int reserved12; int count; };
typedef int (__stdcall *CountCall_6590c0)(Object_6590c0*,int*,unsigned int,unsigned int);
typedef int (__stdcall *QueryCall_6590c0)(Object_6590c0*,const unsigned char*,Object_6590c0**);
typedef int (__stdcall *LastCall_6590c0)(Object_6590c0*);
extern "C" unsigned char literal_6590c0[];
extern "C" int (__stdcall *import_6590c0)(Object_6590c0*,Object_6590c0*);
extern "C" int __fastcall recover_6590c0(Object_6590c0* first,Collection_6590c0* collection) {
 int count=collection->count;
 int status=((CountCall_6590c0)first->slots[4])(first,&count,4,0);
 if(status<0) return status;
 for(int index=0;index<count;++index) {
  Object_6590c0** items=collection->items;
  Object_6590c0* found=0;
  Object_6590c0* element=items[index];
  status=((QueryCall_6590c0)element->slots[0])(element,literal_6590c0,&found);
  if(status<0) return status;
  status=import_6590c0(found,first);
  if(status<0) return status;
  status=((LastCall_6590c0)found->slots[2])(found);
  if(status<0) return status;
 }
 return 0;
}
