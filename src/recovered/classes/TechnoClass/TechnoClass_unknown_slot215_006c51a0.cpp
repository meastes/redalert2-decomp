// void TechnoClass::unknown_slot215(int cell) (0x006C51A0, slot 215)
// Slot 212 with slot 227's weapon when that weapon's type has +0x112,
// otherwise slot 213.
#include "shared/techno.hpp"

void TechnoClass::unknown_slot215(int cell)
{
    int weapon = unknown_slot227();
    WeaponStruct *slot = unknown_slot231(weapon);
    if (slot != 0 && slot->WeaponType != 0 && slot->WeaponType->unknown_112) {
        unknown_slot212(cell, weapon);
    } else {
        unknown_slot213(cell);
    }
}
