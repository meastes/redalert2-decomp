struct Object_658b40 { unsigned int* slots; };
struct Collection_658b40 { unsigned int reserved0; Object_658b40** items; unsigned int reserved8; unsigned int reserved12; int count; };
typedef int (__stdcall *CountCall_658b40)(Object_658b40*,int*,unsigned int,unsigned int);
typedef int (__stdcall *QueryCall_658b40)(Object_658b40*,const unsigned char*,Object_658b40**);
typedef int (__stdcall *LastCall_658b40)(Object_658b40*);
extern "C" unsigned char literal_658b40[];
extern "C" int (__stdcall *import_658b40)(Object_658b40*,Object_658b40*);
extern "C" int __fastcall recover_658b40(Object_658b40* first,Collection_658b40* collection) {
 int count=collection->count;
 int status=((CountCall_658b40)first->slots[4])(first,&count,4,0);
 if(status<0) return status;
 for(int index=0;index<count;++index) {
  Object_658b40** items=collection->items;
  Object_658b40* found=0;
  Object_658b40* element=items[index];
  status=((QueryCall_658b40)element->slots[0])(element,literal_658b40,&found);
  if(status<0) return status;
  status=import_658b40(found,first);
  if(status<0) return status;
  status=((LastCall_658b40)found->slots[2])(found);
  if(status<0) return status;
 }
 return 0;
}
