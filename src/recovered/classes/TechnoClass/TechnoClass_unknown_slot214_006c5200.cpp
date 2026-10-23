// void TechnoClass::unknown_slot214(CoordStruct const &coord) (0x006C5200, slot 214)
// Slot 213 for the cell of a coordinate.
#include "shared/techno.hpp"
// @ref ?Cell_At@UnknownMap8324E0@@QAEAAVUnknownPlacementCellView@@ABUCoordStruct@@@Z=00548000
// @ref ?unknown_map_8324e0@@3VUnknownMap8324E0@@A=008324e0

void TechnoClass::unknown_slot214(CoordStruct const &coord)
{
    AbstractClass *cell = (AbstractClass *)&unknown_map_8324e0.Cell_At(coord);
    unknown_slot212(cell, unknown_slot174(cell));
}
