// void TechnoClass::unknown_slot214(CoordStruct const &coord) (0x006C5200, slot 214)
// Slot 213 for the cell of a coordinate.
#include "shared/techno.hpp"
// @ref ?Unknown_00548000@UnknownMap8324E0@@QAEHABUCoordStruct@@@Z=00548000
// @ref ?unknown_map_8324e0@@3VUnknownMap8324E0@@A=008324e0

void TechnoClass::unknown_slot214(CoordStruct const &coord)
{
    AbstractClass *cell = (AbstractClass *)unknown_map_8324e0.Unknown_00548000(coord);
    unknown_slot212(cell, unknown_slot174(cell));
}
