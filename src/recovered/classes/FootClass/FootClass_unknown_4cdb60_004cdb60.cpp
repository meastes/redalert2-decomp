// void FootClass::unknown_4cdb60() (0x004CDB60)
// Replaces +0x4BC by the map's cell object (0x00548070) at the cell of its
// coordinate, stored at +0x4B8.
#include "shared/foot.hpp"
// @ref ?Unknown_00548070@UnknownMap8324E0@@QAEHABUCellStruct@@@Z=00548070
// @ref ?unknown_map_8324e0@@3VUnknownMap8324E0@@A=008324e0

void FootClass::unknown_4cdb60()
{
    CellStruct cell = Coord_Cell(unknown_4bc->Center_Coord());
    unknown_4b8 = (AbstractClass *)unknown_map_8324e0.Unknown_00548070(cell);
    unknown_4bc = 0;
}
