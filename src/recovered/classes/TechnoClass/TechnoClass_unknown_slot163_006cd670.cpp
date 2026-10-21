// int TechnoClass::unknown_slot163() (0x006CD670, slot 163)
// Whether slot 230 has a weapon.
#include "shared/techno.hpp"

int TechnoClass::unknown_slot163()
{
    WeaponStruct *weapon = unknown_slot230();
    if (weapon && weapon->WeaponType) {
        return true;
    }
    return false;
}
