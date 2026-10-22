// void UnknownWideString_007709e0::To_Lower() -- 0x007709E0
// Purpose: converts the ASCII letters of the wide text (+0x00) to lowercase in
// place (tolower); a null buffer is left alone.
// Assumptions: the wide-string class of 0x0076FDD0; name hypothesis.
// @ref _wcslen=00783605

extern "C" unsigned int __cdecl wcslen(unsigned short const *string);
extern "C" int __cdecl tolower(int character);

class UnknownWideString_007709e0 {
public:
    void To_Lower();
    // The length, 0 without a buffer (inline).
    unsigned Length() const
    {
        if (Text == 0) {
            return 0;
        }
        return wcslen(Text);
    }
    unsigned short *Text;                   // +0x00
};

void UnknownWideString_007709e0::To_Lower()
{
    for (unsigned index = 0; index < Length(); index++) {
        if (Text[index] >= 'A' && Text[index] <= 'Z') {
            Text[index] = tolower(Text[index]);
        }
    }
}
