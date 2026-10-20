struct Object_659040 { unsigned int* slots; };
struct Collection_659040 { unsigned int reserved0; Object_659040** items; unsigned int reserved8; unsigned int reserved12; int count; };
typedef int (__stdcall *CountCall_659040)(Object_659040*,int*,unsigned int,unsigned int);
typedef int (__stdcall *QueryCall_659040)(Object_659040*,const unsigned char*,Object_659040**);
typedef int (__stdcall *LastCall_659040)(Object_659040*);
extern "C" unsigned char literal_659040[];
extern "C" int (__stdcall *import_659040)(Object_659040*,Object_659040*);
extern "C" int __fastcall recover_659040(Object_659040* first,Collection_659040* collection) {
 int count=collection->count;
 int status=((CountCall_659040)first->slots[4])(first,&count,4,0);
 if(status<0) return status;
 for(int index=0;index<count;++index) {
  Object_659040** items=collection->items;
  Object_659040* found=0;
  Object_659040* element=items[index];
  status=((QueryCall_659040)element->slots[0])(element,literal_659040,&found);
  if(status<0) return status;
  status=import_659040(found,first);
  if(status<0) return status;
  status=((LastCall_659040)found->slots[2])(found);
  if(status<0) return status;
 }
 return 0;
}
