// void UnknownResettable_00408400::unknown_reset() -- 0x00408400
// Purpose: zeroes +0x00, +0x04, +0x14 and +0x18, then resets the member at
// +0x08 (0x004071F0). No direct callers. Types not identified.
// @ref ?unknown_reset_4071f0@UnknownMember_00408400@@QAEXXZ=004071f0

struct UnknownMember_00408400 {
    void unknown_reset_4071f0();
    int unknown_00[3];
};

struct UnknownResettable_00408400 {
    void unknown_reset_00408400();

    int unknown_00;
    int unknown_04;
    UnknownMember_00408400 unknown_08;
    int unknown_14;
    int unknown_18;
};

void UnknownResettable_00408400::unknown_reset_00408400()
{
    unknown_00 = 0;
    unknown_04 = 0;
    unknown_14 = 0;
    unknown_18 = 0;
    unknown_08.unknown_reset_4071f0();
}
