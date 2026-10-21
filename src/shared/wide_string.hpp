// WideString: a heap-allocated, null-terminated 16-bit character string
// (the wide counterpart of Wstring; members 0x0076F9B0-0x007711xx).
//
// Evidence: one owned pointer, wcslen-based length (0x007704A0), wcstol
// conversion (0x00771070), operator delete in the destructor (0x0076FA50);
// MSChoice.cpp splits L","-separated lines with it. The class name is a
// hypothesis (no RTTI); member names describe behaviour.
#ifndef RA2_SHARED_WIDE_STRING_HPP
#define RA2_SHARED_WIDE_STRING_HPP

class WideString {
public:
    WideString();                                       // 0x0076F9B0
    WideString(unsigned short const *string);           // 0x0076F9C0
    WideString(WideString const &other);                // 0x0076FA10
    ~WideString();                                      // 0x0076FA50

    WideString &operator=(unsigned short const *string);   // 0x0076FB70
    WideString &operator=(WideString const &other);     // 0x0076FBD0
    // The text, or an empty string when null (0x007703F0).
    unsigned short const *Get() const;
    unsigned Length() const;                            // 0x007704A0
    // Wide counterpart of Wstring::Get_Token (0x00770D50).
    int Get_Token(int start, unsigned short const *separators, WideString &token) const;
    // wcstol(text, 0, 10) (0x00771070).
    int As_Integer() const;

private:
    unsigned short *Buffer;     // +0x00
};

#endif
