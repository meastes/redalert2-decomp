struct Object_658f40 { unsigned int* slots; };
struct Collection_658f40 { unsigned int reserved0; Object_658f40** items; unsigned int reserved8; unsigned int reserved12; int count; };
typedef int (__stdcall *CountCall_658f40)(Object_658f40*,int*,unsigned int,unsigned int);
typedef int (__stdcall *QueryCall_658f40)(Object_658f40*,const unsigned char*,Object_658f40**);
typedef int (__stdcall *LastCall_658f40)(Object_658f40*);
extern "C" unsigned char literal_658f40[];
extern "C" int (__stdcall *import_658f40)(Object_658f40*,Object_658f40*);
extern "C" int __fastcall recover_658f40(Object_658f40* first,Collection_658f40* collection) {
 int count=collection->count;
 int status=((CountCall_658f40)first->slots[4])(first,&count,4,0);
 if(status<0) return status;
 for(int index=0;index<count;++index) {
  Object_658f40** items=collection->items;
  Object_658f40* found=0;
  Object_658f40* element=items[index];
  status=((QueryCall_658f40)element->slots[0])(element,literal_658f40,&found);
  if(status<0) return status;
  status=import_658f40(found,first);
  if(status<0) return status;
  status=((LastCall_658f40)found->slots[2])(found);
  if(status<0) return status;
 }
 return 0;
}
