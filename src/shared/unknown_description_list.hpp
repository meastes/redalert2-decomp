#ifndef RA2_UNKNOWN_DESCRIPTION_LIST_HPP
#define RA2_UNKNOWN_DESCRIPTION_LIST_HPP
#include "shared/vector_class.hpp"
#include "shared/ccini_class.hpp"
#ifndef _WCHAR_T_DEFINED
#define _WCHAR_T_DEFINED
typedef unsigned short wchar_t;
#endif
// Observed record size 0x44. The original owning class is unresolved.
struct UnknownDescriptionRecord_00490E00 {
 int unknown_00;
 wchar_t *Name; // +04
 int unknown_08;
 char *unknown_0c;
 DynamicVectorClass<char *> unknown_10;
 DynamicVectorClass<char *> unknown_28;
 char *unknown_40;
};
class UnknownDescriptionList_00490E00 {
public:
 ~UnknownDescriptionList_00490E00();
 bool Get_Record_00490C50(int index, UnknownDescriptionRecord_00490E00 **record);
 bool Get_Count_00490C90(int *count) const;
 bool Copy_Names(DynamicVectorClass<wchar_t *> &names);
 CCINIClass Ini; // +0, composition hypothesis: canonical sizeof(CCINIClass)==0x50
 UnknownDescriptionRecord_00490E00 *Entries; // +50
 int Count; // +54
 bool Initialized; // +58
};
#endif


typedef char DescriptionRecord_size_check[(sizeof(UnknownDescriptionRecord_00490E00)==0x44)?1:-1];

typedef char Description_INI_prefix_size_check[(sizeof(CCINIClass)==0x50)?1:-1];
