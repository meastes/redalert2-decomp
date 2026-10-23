#ifndef RA2_UNKNOWN_DESCRIPTION_LIST_HPP
#define RA2_UNKNOWN_DESCRIPTION_LIST_HPP
#include "shared/vector_class.hpp"
#ifndef _WCHAR_T_DEFINED
#define _WCHAR_T_DEFINED
typedef unsigned short wchar_t;
#endif
// Observed record size 0x44. The original owning class is unresolved.
struct UnknownDescriptionRecord_00490E00 {
 int unknown_00;
 wchar_t const *Name; // +04
 char unknown_08[0x44-8];
};
class UnknownDescriptionList_00490E00 {
public:
 bool Copy_Names(DynamicVectorClass<wchar_t *> &names);
 char unknown_00[0x50];
 UnknownDescriptionRecord_00490E00 *Entries; // +50
 int Count; // +54
 bool Initialized; // +58
};
#endif

