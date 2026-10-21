// Wstring::operator char const *() const (0x0076E730)
// Conversion to the text, or the empty string when null.
// @ref ??_C@_00A@?$AA@=0083c55c
#include "shared/wstring.hpp"

Wstring::operator char const *() const
{
    return (Buffer == 0) ? "" : Buffer;
}
