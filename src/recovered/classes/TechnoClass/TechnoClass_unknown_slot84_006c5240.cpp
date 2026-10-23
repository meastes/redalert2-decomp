// bool TechnoClass::unknown_slot84(CoordStruct const &coord, int weapon) (0x006C5240, slot 84)
// Slot 212 for the cell object at coord.
#include "shared/techno.hpp"
// @ref ?unknown_map_8324e0@@3VUnknownMap8324E0@@A=008324e0
// @ref ?Cell_At@UnknownMap8324E0@@QAEAAVUnknownPlacementCellView@@ABUCoordStruct@@@Z=00548000

bool TechnoClass::unknown_slot84(CoordStruct const &coord, int weapon)
{
    return unknown_slot212((AbstractClass *)&unknown_map_8324e0.Cell_At(coord), weapon);
}
