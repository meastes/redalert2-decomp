// bool UnitClass::unknown_slot222(int arg1, int arg2) (0x007099A0, slot 222)
// arg1 is a house (hypothesis: a change of owner). Nothing for the current
// owner; otherwise clears +0x5B8, passes the change on to the unit at
// +0x5B0 (which keeps it, flagged at its +0x5B8), then the foot behaviour
// with arg2 forced to 1.
#include "shared/unit.hpp"
// @ref ?unknown_slot222@FootClass@@UAE_NHH@Z=004ca7d0

bool UnitClass::unknown_slot222(int arg1, int arg2)
{
    if ((HouseClass *)arg1 != House) {
        unknown_5b8 = false;
        UnitClass *unit = (UnitClass *)unknown_5b0;
        if (unit) {
            unit->unknown_slot222(arg1, 1);
            unknown_5b0 = unit;
            unit->unknown_5b8 = true;
        }
        return FootClass::unknown_slot222(arg1, 1);
    }
    return false;
}
