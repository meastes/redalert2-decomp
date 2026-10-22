// bool UnknownWideString_00771540::Contains_Any(wchar_t const *characters) const -- 0x00771540
// Purpose: whether the wide text contains any of `characters` (wcscspn
// stops before the end); false for no characters or no text.
// Assumptions: the wide-string class of shared/wide_string.hpp (members
// 0x0076F9B0-0x007711xx, text pointer at +0x00), declared locally as the
// other sweep members are; name hypothesis.
// @ref _wcslen=00783605
// @ref _wcscspn=00785a5f

extern "C" unsigned int __cdecl wcslen(unsigned short const *string);
extern "C" unsigned int __cdecl wcscspn(unsigned short const *string, unsigned short const *characters);

class UnknownWideString_00771540 {
public:
    bool Contains_Any(unsigned short const *characters) const;
    unsigned short *Text;                   // +0x00
};

bool UnknownWideString_00771540::Contains_Any(unsigned short const *characters) const
{
    if (characters != 0 && Text != 0) {
        unsigned int length = wcslen(Text);
        return wcscspn(Text, characters) < length;
    }
    return false;
}
