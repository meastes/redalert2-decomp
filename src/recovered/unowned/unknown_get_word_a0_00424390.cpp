// int UnknownWordOwner_00424390::unknown_get_word_a0() const -- 0x00424390
// Purpose: returns the unsigned 16-bit field at +0xA0, zero-extended.
// No direct callers; sits in the AnimFile area (0x00424370) but its owner
// type is not identified.
struct UnknownWordOwner_00424390 {
    int unknown_get_word_a0_00424390() const;

    char unknown_00[0xa0];
    unsigned short unknown_a0;
};

int UnknownWordOwner_00424390::unknown_get_word_a0_00424390() const
{
    return unknown_a0;
}
