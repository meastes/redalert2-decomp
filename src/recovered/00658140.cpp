struct Object_658140 { unsigned int* slots; };
struct Collection_658140 { unsigned int reserved0; Object_658140** items; unsigned int reserved8; unsigned int reserved12; int count; };
typedef int (__stdcall *CountCall_658140)(Object_658140*,int*,unsigned int,unsigned int);
typedef int (__stdcall *QueryCall_658140)(Object_658140*,const unsigned char*,Object_658140**);
typedef int (__stdcall *LastCall_658140)(Object_658140*);
extern "C" unsigned char literal_658140[];
extern "C" int (__stdcall *import_658140)(Object_658140*,Object_658140*);
extern "C" int __fastcall recover_658140(Object_658140* first,Collection_658140* collection) {
 int count=collection->count;
 int status=((CountCall_658140)first->slots[4])(first,&count,4,0);
 if(status<0) return status;
 for(int index=0;index<count;++index) {
  Object_658140** items=collection->items;
  Object_658140* found=0;
  Object_658140* element=items[index];
  status=((QueryCall_658140)element->slots[0])(element,literal_658140,&found);
  if(status<0) return status;
  status=import_658140(found,first);
  if(status<0) return status;
  status=((LastCall_658140)found->slots[2])(found);
  if(status<0) return status;
 }
 return 0;
}
