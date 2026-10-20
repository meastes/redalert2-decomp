struct Object_658540 { unsigned int* slots; };
struct Collection_658540 { unsigned int reserved0; Object_658540** items; unsigned int reserved8; unsigned int reserved12; int count; };
typedef int (__stdcall *CountCall_658540)(Object_658540*,int*,unsigned int,unsigned int);
typedef int (__stdcall *QueryCall_658540)(Object_658540*,const unsigned char*,Object_658540**);
typedef int (__stdcall *LastCall_658540)(Object_658540*);
extern "C" unsigned char literal_658540[];
extern "C" int (__stdcall *import_658540)(Object_658540*,Object_658540*);
extern "C" int __fastcall recover_658540(Object_658540* first,Collection_658540* collection) {
 int count=collection->count;
 int status=((CountCall_658540)first->slots[4])(first,&count,4,0);
 if(status<0) return status;
 for(int index=0;index<count;++index) {
  Object_658540** items=collection->items;
  Object_658540* found=0;
  Object_658540* element=items[index];
  status=((QueryCall_658540)element->slots[0])(element,literal_658540,&found);
  if(status<0) return status;
  status=import_658540(found,first);
  if(status<0) return status;
  status=((LastCall_658540)found->slots[2])(found);
  if(status<0) return status;
 }
 return 0;
}
