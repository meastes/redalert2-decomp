struct Object_658440 { unsigned int* slots; };
struct Collection_658440 { unsigned int reserved0; Object_658440** items; unsigned int reserved8; unsigned int reserved12; int count; };
typedef int (__stdcall *CountCall_658440)(Object_658440*,int*,unsigned int,unsigned int);
typedef int (__stdcall *QueryCall_658440)(Object_658440*,const unsigned char*,Object_658440**);
typedef int (__stdcall *LastCall_658440)(Object_658440*);
extern "C" unsigned char literal_658440[];
extern "C" int (__stdcall *import_658440)(Object_658440*,Object_658440*);
extern "C" int __fastcall recover_658440(Object_658440* first,Collection_658440* collection) {
 int count=collection->count;
 int status=((CountCall_658440)first->slots[4])(first,&count,4,0);
 if(status<0) return status;
 for(int index=0;index<count;++index) {
  Object_658440** items=collection->items;
  Object_658440* found=0;
  Object_658440* element=items[index];
  status=((QueryCall_658440)element->slots[0])(element,literal_658440,&found);
  if(status<0) return status;
  status=import_658440(found,first);
  if(status<0) return status;
  status=((LastCall_658440)found->slots[2])(found);
  if(status<0) return status;
 }
 return 0;
}
