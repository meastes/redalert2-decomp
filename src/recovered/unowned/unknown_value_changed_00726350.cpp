// bool UnknownOwner_00726350::unknown_value_changed() -- 0x00726350
// Purpose: whether the value of the object at +0x0C (0x0072D290) differs
// from the copy kept at +0x30.
// Assumptions: owner and value unidentified.
// @ref ?unknown_value_72d290@UnknownSource_00726350@@QAEHXZ=0072d290

struct UnknownSource_00726350 {
    int unknown_value_72d290();             // 0x0072D290
};
struct UnknownOwner_00726350 {
    char unknown_00[0x0C];
    UnknownSource_00726350 *unknown_0c;     // +0x0C
    char unknown_10[0x30 - 0x10];
    int unknown_30;                         // +0x30
    bool unknown_value_changed();
};

bool UnknownOwner_00726350::unknown_value_changed()
{
    int value = unknown_0c->unknown_value_72d290();
    return unknown_30 != value;
}
