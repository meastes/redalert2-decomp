// int UnknownWordOwner_004243a0::unknown_get_word_a2() const -- 0x004243A0
// Purpose: returns the unsigned 16-bit field at +0xA2, zero-extended.
// No direct callers; sits in the AnimFile area (0x00424370) but its owner
// type is not identified.
struct UnknownWordOwner_004243a0 {
    int unknown_get_word_a2_004243a0() const;

    char unknown_00[0xa2];
    unsigned short unknown_a2;
};

int UnknownWordOwner_004243a0::unknown_get_word_a2_004243a0() const
{
    return unknown_a2;
}
