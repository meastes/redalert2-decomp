// UnknownWideString_0076FDD0 &UnknownWideString_0076FDD0::operator+=(UnknownWideString_0076FDD0 const &other) -- 0x0076FE50
// Purpose: appends another wide string (an empty one, 0x00839D4C, when
// it has no buffer) through operator+=(wchar_t const *) (0x0076FDD0,
// expanded inline).
// Assumptions: a wide-character string class (buffer pointer at +0x00)
// next to Wstring; its name is unknown.
// @ref ?unknown_empty_wide_839d4c@@3PAGA=00839d4c
// @ref _wcslen=00783605
// @ref _wcscpy=00783689
// @ref _wcscat=0078365f
// @ref ??2@YAPAXI@Z=00782017
// @ref ??3@YAXPAX@Z=00781d3b

extern "C" unsigned int __cdecl wcslen(unsigned short const *string);
extern "C" unsigned short *__cdecl wcscpy(unsigned short *dest, unsigned short const *source);
extern "C" unsigned short *__cdecl wcscat(unsigned short *dest, unsigned short const *source);

extern unsigned short unknown_empty_wide_839d4c[];

class UnknownWideString_0076fdd0 {
public:
    // 0x0076FDD0, expanded here.
    UnknownWideString_0076fdd0 &operator+=(unsigned short const *text)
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
    UnknownWideString_0076fdd0 &operator+=(UnknownWideString_0076fdd0 const &other);
    unsigned short *Text;                   // +0x00
};

UnknownWideString_0076fdd0 &UnknownWideString_0076fdd0::operator+=(UnknownWideString_0076fdd0 const &other)
{
    return *this += (other.Text != 0 ? other.Text : unknown_empty_wide_839d4c);
}
