// UnknownWideString_0076FDD0 &UnknownWideString_0076FDD0::operator+=(wchar_t const *text) -- 0x0076FDD0
// Purpose: appends a wide string: allocates room for both (twice the
// characters needed, as the original), copies the old text (or starts
// empty), appends text and frees the old buffer. A null text is ignored.
// Assumptions: a wide-character string class (buffer pointer at +0x00)
// next to Wstring; its name is unknown.
// @ref _wcslen=00783605
// @ref _wcscpy=00783689
// @ref _wcscat=0078365f
// @ref ??2@YAPAXI@Z=00782017
// @ref ??3@YAXPAX@Z=00781d3b

extern "C" unsigned int __cdecl wcslen(unsigned short const *string);
extern "C" unsigned short *__cdecl wcscpy(unsigned short *dest, unsigned short const *source);
extern "C" unsigned short *__cdecl wcscat(unsigned short *dest, unsigned short const *source);

class UnknownWideString_0076fdd0 {
public:
    UnknownWideString_0076fdd0 &operator+=(unsigned short const *text);
    unsigned short *Text;                   // +0x00
};

UnknownWideString_0076fdd0 &UnknownWideString_0076fdd0::operator+=(unsigned short const *text)
{
    if (text != 0) {
        unsigned short *old = Text;
        int length = wcslen(text) + 1;
        if (old != 0) {
            length += wcslen(old);
        }
        Text = new unsigned short[length * 2];
        if (old != 0) {
            wcscpy(Text, old);
        } else {
            Text[0] = 0;
        }
        wcscat(Text, text);
        if (old != 0) {
            delete [] old;
        }
    }
    return *this;
}
