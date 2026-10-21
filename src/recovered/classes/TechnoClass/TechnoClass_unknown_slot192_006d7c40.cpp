// bool TechnoClass::unknown_slot192(HouseClass *house) (0x006D7C40, slot 192)
// Cell test 0x0047C2E0 for a house.
#include "shared/techno.hpp"
// @ref ?Unknown_00548000@UnknownMap8324E0@@QAEHABUCoordStruct@@@Z=00548000
// @ref ?unknown_47c2e0@UnknownCellClass@@QAE_NH@Z=0047c2e0

bool TechnoClass::unknown_slot192(HouseClass *house)
{
    if (house) {
        return Map_Cell(Center_Coord())->unknown_47c2e0(house->unknown_30);
    }
    return false;
}
