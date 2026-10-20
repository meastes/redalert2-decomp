struct Object_658a40 { unsigned int* slots; };
struct Collection_658a40 { unsigned int reserved0; Object_658a40** items; unsigned int reserved8; unsigned int reserved12; int count; };
typedef int (__stdcall *CountCall_658a40)(Object_658a40*,int*,unsigned int,unsigned int);
typedef int (__stdcall *QueryCall_658a40)(Object_658a40*,const unsigned char*,Object_658a40**);
typedef int (__stdcall *LastCall_658a40)(Object_658a40*);
extern "C" unsigned char literal_658a40[];
extern "C" int (__stdcall *import_658a40)(Object_658a40*,Object_658a40*);
extern "C" int __fastcall recover_658a40(Object_658a40* first,Collection_658a40* collection) {
 int count=collection->count;
 int status=((CountCall_658a40)first->slots[4])(first,&count,4,0);
 if(status<0) return status;
 for(int index=0;index<count;++index) {
  Object_658a40** items=collection->items;
  Object_658a40* found=0;
  Object_658a40* element=items[index];
  status=((QueryCall_658a40)element->slots[0])(element,literal_658a40,&found);
  if(status<0) return status;
  status=import_658a40(found,first);
  if(status<0) return status;
  status=((LastCall_658a40)found->slots[2])(found);
  if(status<0) return status;
 }
 return 0;
}
