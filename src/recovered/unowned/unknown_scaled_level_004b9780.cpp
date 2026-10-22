// int __fastcall unknown_scaled_level(UnknownLevelOwner_004b9780 const *) -- 0x004B9780
// Purpose: the value of the object at +0x54 (0x006C22A0; 0 without one)
// divided by 54 and clamped to 1..255. No direct callers. Types not
// identified (0x006C22A0 is in the Techno.cpp range).
// @ref ?unknown_value_6c22a0@UnknownLevelSource_004b9780@@QAEHXZ=006c22a0

class UnknownLevelSource_004b9780 {
public:
    int unknown_value_6c22a0();
};

struct UnknownLevelOwner_004b9780 {
    char unknown_00[0x54];
    UnknownLevelSource_004b9780 *source;    // +0x54
};

int __fastcall unknown_scaled_level_004b9780(UnknownLevelOwner_004b9780 const *owner)
{
    int value = 0;
    if (owner->source != 0) {
        value = owner->source->unknown_value_6c22a0();
    }
    value /= 54;
    if (value < 1) {
        return 1;
    }
    if (value > 255) {
        value = 255;
    }
    return value;
}
