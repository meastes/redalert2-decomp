struct Object_659140 { unsigned int* slots; };
struct Collection_659140 { unsigned int reserved0; Object_659140** items; unsigned int reserved8; unsigned int reserved12; int count; };
typedef int (__stdcall *CountCall_659140)(Object_659140*,int*,unsigned int,unsigned int);
typedef int (__stdcall *QueryCall_659140)(Object_659140*,const unsigned char*,Object_659140**);
typedef int (__stdcall *LastCall_659140)(Object_659140*);
extern "C" unsigned char literal_659140[];
extern "C" int (__stdcall *import_659140)(Object_659140*,Object_659140*);
extern "C" int __fastcall recover_659140(Object_659140* first,Collection_659140* collection) {
 int count=collection->count;
 int status=((CountCall_659140)first->slots[4])(first,&count,4,0);
 if(status<0) return status;
 for(int index=0;index<count;++index) {
  Object_659140** items=collection->items;
  Object_659140* found=0;
  Object_659140* element=items[index];
  status=((QueryCall_659140)element->slots[0])(element,literal_659140,&found);
  if(status<0) return status;
  status=import_659140(found,first);
  if(status<0) return status;
  status=((LastCall_659140)found->slots[2])(found);
  if(status<0) return status;
 }
 return 0;
}
