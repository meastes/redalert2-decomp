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
    // Comparisons (wcscmp); two null strings are equal, a null and a
    // non-null one are not (0x0076FA70, 0x0076FAB0).
    bool operator==(unsigned short const *string) const;
    bool operator==(WideString const &other) const;
    // As operator=(string), returning a 16-bit 1 (0x007708F0; name and return type hypotheses).
    short Set(unsigned short const *string);
    // The text, or an empty string when null (0x007703F0).
    unsigned short const *Get() const;
    // The same (a second copy, 0x00770430; MultiplayerTeam passes the team
    // name through it).
    unsigned short const *unknown_text_770430() const;
    unsigned Length() const;                            // 0x007704A0
    // A copy with string appended (0x0076FED0; the new buffer is sized at
    // four bytes per character).
    WideString operator+(unsigned short const *string) const;
    // Wide counterpart of Wstring::Get_Token (0x00770D50).
    int Get_Token(int start, unsigned short const *separators, WideString &token) const;
    // wcstol(text, 0, 10) (0x00771070).
    int As_Integer() const;

private:
    unsigned short *Buffer;     // +0x00
};

// left followed by right (0x00771460; result through ECX, left in EDX).
WideString __fastcall operator+(WideString const &left, WideString const &right);

#endif
