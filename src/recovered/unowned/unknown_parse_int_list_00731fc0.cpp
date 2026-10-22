// void __fastcall unknown_parse_int_list(Wstring const &text, DynamicVectorClass<int> &list) -- 0x00731FC0
// Purpose: replaces list with the integers of a comma-separated text
// (Wstring::Get_Token / As_Integer).
// Assumptions: the element type (int, from As_Integer) and the name are
// hypotheses; no direct callers.
#include "shared/wstring.hpp"
#define VECTOR_IMPLEMENT_ALL
#include "shared/vector_class.hpp"
// @ref ??0Wstring@@QAE@XZ=0076d910
// @ref ??1Wstring@@QAE@XZ=0076d9e0
// @ref ?Get_Token@Wstring@@QBEHHPBDAAV1@@Z=0076f200
// @ref ?As_Integer@Wstring@@QBEHXZ=0076f570
// @ref ??_C@_01KMAE@?0?$AA@=007ce9c0

void __fastcall unknown_parse_int_list(Wstring const &text, DynamicVectorClass<int> &list)
{
    list.Clear();
    Wstring token;
    int position = text.Get_Token(0, ",", token);
    while (position != -1) {
        list.Add(token.As_Integer());
        position = text.Get_Token(position, ",", token);
    }
}
