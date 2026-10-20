struct Object_658e40 { unsigned int* slots; };
struct Collection_658e40 { unsigned int reserved0; Object_658e40** items; unsigned int reserved8; unsigned int reserved12; int count; };
typedef int (__stdcall *CountCall_658e40)(Object_658e40*,int*,unsigned int,unsigned int);
typedef int (__stdcall *QueryCall_658e40)(Object_658e40*,const unsigned char*,Object_658e40**);
typedef int (__stdcall *LastCall_658e40)(Object_658e40*);
extern "C" unsigned char literal_658e40[];
extern "C" int (__stdcall *import_658e40)(Object_658e40*,Object_658e40*);
extern "C" int __fastcall recover_658e40(Object_658e40* first,Collection_658e40* collection) {
 int count=collection->count;
 int status=((CountCall_658e40)first->slots[4])(first,&count,4,0);
 if(status<0) return status;
 for(int index=0;index<count;++index) {
  Object_658e40** items=collection->items;
  Object_658e40* found=0;
  Object_658e40* element=items[index];
  status=((QueryCall_658e40)element->slots[0])(element,literal_658e40,&found);
  if(status<0) return status;
  status=import_658e40(found,first);
  if(status<0) return status;
  status=((LastCall_658e40)found->slots[2])(found);
  if(status<0) return status;
 }
 return 0;
}
