struct Object_658240 { unsigned int* slots; };
struct Collection_658240 { unsigned int reserved0; Object_658240** items; unsigned int reserved8; unsigned int reserved12; int count; };
typedef int (__stdcall *CountCall_658240)(Object_658240*,int*,unsigned int,unsigned int);
typedef int (__stdcall *QueryCall_658240)(Object_658240*,const unsigned char*,Object_658240**);
typedef int (__stdcall *LastCall_658240)(Object_658240*);
extern "C" unsigned char literal_658240[];
extern "C" int (__stdcall *import_658240)(Object_658240*,Object_658240*);
extern "C" int __fastcall recover_658240(Object_658240* first,Collection_658240* collection) {
 int count=collection->count;
 int status=((CountCall_658240)first->slots[4])(first,&count,4,0);
 if(status<0) return status;
 for(int index=0;index<count;++index) {
  Object_658240** items=collection->items;
  Object_658240* found=0;
  Object_658240* element=items[index];
  status=((QueryCall_658240)element->slots[0])(element,literal_658240,&found);
  if(status<0) return status;
  status=import_658240(found,first);
  if(status<0) return status;
  status=((LastCall_658240)found->slots[2])(found);
  if(status<0) return status;
 }
 return 0;
}
