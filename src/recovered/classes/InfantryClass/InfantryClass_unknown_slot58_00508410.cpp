// void InfantryClass::unknown_slot58(CoordStruct const &coord) (0x00508410, slot 58)
// Occupies the coordinate's spot: on a bridge cell at or above bridge
// height the bridge-level bit and owner, otherwise the ground ones.
#include "shared/infantry.hpp"
// @ref ?Unknown_004763D0@@YIHABUCoordStruct@@@Z=004763d0
// @ref ?unknown_map_8324e0@@3VUnknownMap8324E0@@A=008324e0
// @ref ?Cell_At@UnknownMap8324E0@@QAEAAVUnknownPlacementCellView@@ABUCoordStruct@@@Z=00548000
// @ref ?Unknown_0055A280@UnknownMap8324E0@@QAEHABUCoordStruct@@@Z=0055a280
// @ref ?unknown_bridge_height_a41120@@3HA=00a41120

void InfantryClass::unknown_slot58(CoordStruct const &coord)
{
    int spot = Unknown_004763D0(coord);
    UnknownCellClass *cell = Map_Cell(coord);
    if (unknown_map_8324e0.Unknown_0055A280(coord) + unknown_bridge_height_a41120 <= coord.Z && (cell->Flags & 0x100)) {
        cell->unknown_128.Composite |= 1 << spot;
        cell->unknown_58 = Owner();
    } else {
        cell->unknown_124.Composite |= 1 << spot;
        cell->unknown_54 = Owner();
    }
}
