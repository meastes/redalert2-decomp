// bool UnknownWideString_00771080::Is_Narrow() const -- 0x00771080
// Purpose: whether every character of the wide text is below 0x100 (true
// for no buffer).
// Assumptions: the wide-string class of 0x0076FDD0; name hypothesis.
// @ref _wcslen=00783605

extern "C" unsigned int __cdecl wcslen(unsigned short const *string);

class UnknownWideString_00771080 {
public:
    bool Is_Narrow() const;
    unsigned short *Text;                   // +0x00
};

bool UnknownWideString_00771080::Is_Narrow() const
{
    if (Text != 0) {
        int length = wcslen(Text);
        for (int index = 0; index < length; index++) {
            if (Text[index] >= 0x100) {
                return false;
            }
        }
    }
    return true;
}
