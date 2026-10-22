// void UnknownWideString_00770ad0::To_Upper() -- 0x00770AD0
// Purpose: converts the ASCII letters of the wide text (+0x00) to uppercase in
// place (toupper); a null buffer is left alone.
// Assumptions: the wide-string class of 0x0076FDD0; name hypothesis.
// @ref _wcslen=00783605

extern "C" unsigned int __cdecl wcslen(unsigned short const *string);
extern "C" int __cdecl toupper(int character);

class UnknownWideString_00770ad0 {
public:
    void To_Upper();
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

void UnknownWideString_00770ad0::To_Upper()
{
    for (unsigned index = 0; index < Length(); index++) {
        if (Text[index] >= 'a' && Text[index] <= 'z') {
            Text[index] = toupper(Text[index]);
        }
    }
}
