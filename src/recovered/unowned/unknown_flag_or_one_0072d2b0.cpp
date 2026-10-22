// int UnknownOwner_0072D2B0::unknown_value() const -- 0x0072D2B0
// Purpose: the byte at +0x14 of the object at +0x0C, 1 without one.
// Assumptions: owner and object unidentified.

struct UnknownPart_0072d2b0 {
    char unknown_00[0x14];
    unsigned char unknown_14;               // +0x14
};
struct UnknownOwner_0072d2b0 {
    char unknown_00[0x0C];
    UnknownPart_0072d2b0 *unknown_0c;       // +0x0C
    int unknown_value() const;
};

int UnknownOwner_0072d2b0::unknown_value() const
{
    if (unknown_0c != 0) {
        return unknown_0c->unknown_14;
    }
    return 1;
}
