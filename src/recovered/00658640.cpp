struct Object_658640 { unsigned int* slots; };
struct Collection_658640 { unsigned int reserved0; Object_658640** items; unsigned int reserved8; unsigned int reserved12; int count; };
typedef int (__stdcall *CountCall_658640)(Object_658640*,int*,unsigned int,unsigned int);
typedef int (__stdcall *QueryCall_658640)(Object_658640*,const unsigned char*,Object_658640**);
typedef int (__stdcall *LastCall_658640)(Object_658640*);
extern "C" unsigned char literal_658640[];
extern "C" int (__stdcall *import_658640)(Object_658640*,Object_658640*);
extern "C" int __fastcall recover_658640(Object_658640* first,Collection_658640* collection) {
 int count=collection->count;
 int status=((CountCall_658640)first->slots[4])(first,&count,4,0);
 if(status<0) return status;
 for(int index=0;index<count;++index) {
  Object_658640** items=collection->items;
  Object_658640* found=0;
  Object_658640* element=items[index];
  status=((QueryCall_658640)element->slots[0])(element,literal_658640,&found);
  if(status<0) return status;
  status=import_658640(found,first);
  if(status<0) return status;
  status=((LastCall_658640)found->slots[2])(found);
  if(status<0) return status;
 }
 return 0;
}
