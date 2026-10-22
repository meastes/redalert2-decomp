// bool UnknownWideString_00770950::Set_Char(unsigned short character, unsigned index) -- 0x00770950
// Purpose: replaces character `index` of the wide text; false when the
// index is past the end.
// Assumptions: the wide-string class of 0x0076FDD0; name hypothesis.
// @ref _wcslen=00783605

extern "C" unsigned int __cdecl wcslen(unsigned short const *string);

class UnknownWideString_00770950 {
public:
    bool Set_Char(unsigned short character, unsigned index);
    unsigned short *Text;                   // +0x00
};

bool UnknownWideString_00770950::Set_Char(unsigned short character, unsigned index)
{
    if (index >= wcslen(Text)) {
        return false;
    }
    Text[index] = character;
    return true;
}
