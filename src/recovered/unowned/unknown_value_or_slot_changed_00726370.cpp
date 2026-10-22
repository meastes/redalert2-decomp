// bool UnknownOwner_00726370::unknown_changed(int slot) -- 0x00726370
// Purpose: whether the value of the object at +0x0C (0x0072D290) differs
// from the copy at +0x30, or else whether its second value (0x0072D2D0)
// differs from the copy kept in slot `slot` (+0x34 array).
// Assumptions: owner and values unidentified (as 0x00726350).
// @ref ?unknown_value_72d290@UnknownSource_00726370@@QAEHXZ=0072d290
// @ref ?unknown_value_72d2d0@UnknownSource_00726370@@QAEHXZ=0072d2d0

struct UnknownSource_00726370 {
    int unknown_value_72d290();             // 0x0072D290
    int unknown_value_72d2d0();             // 0x0072D2D0
};
struct UnknownOwner_00726370 {
    char unknown_00[0x0C];
    UnknownSource_00726370 *unknown_0c;     // +0x0C
    char unknown_10[0x30 - 0x10];
    int unknown_30;                         // +0x30
    int unknown_34[1];                      // +0x34
    bool unknown_changed(int slot);
};

bool UnknownOwner_00726370::unknown_changed(int slot)
{
    int value = unknown_0c->unknown_value_72d290();
    if (unknown_30 != value) {
        return true;
    }
    value = unknown_0c->unknown_value_72d2d0();
    return unknown_34[slot] != value ? true : false;
}
