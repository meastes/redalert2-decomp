struct Object_658340 { unsigned int* slots; };
struct Collection_658340 { unsigned int reserved0; Object_658340** items; unsigned int reserved8; unsigned int reserved12; int count; };
typedef int (__stdcall *CountCall_658340)(Object_658340*,int*,unsigned int,unsigned int);
typedef int (__stdcall *QueryCall_658340)(Object_658340*,const unsigned char*,Object_658340**);
typedef int (__stdcall *LastCall_658340)(Object_658340*);
extern "C" unsigned char literal_658340[];
extern "C" int (__stdcall *import_658340)(Object_658340*,Object_658340*);
extern "C" int __fastcall recover_658340(Object_658340* first,Collection_658340* collection) {
 int count=collection->count;
 int status=((CountCall_658340)first->slots[4])(first,&count,4,0);
 if(status<0) return status;
 for(int index=0;index<count;++index) {
  Object_658340** items=collection->items;
  Object_658340* found=0;
  Object_658340* element=items[index];
  status=((QueryCall_658340)element->slots[0])(element,literal_658340,&found);
  if(status<0) return status;
  status=import_658340(found,first);
  if(status<0) return status;
  status=((LastCall_658340)found->slots[2])(found);
  if(status<0) return status;
 }
 return 0;
}
