// bool FootClass::unknown_4cc400(int arg1) (0x004CC400)
// With nothing at +0x494: the cell chosen by 0x004CC100; true when the unit
// already stands there, otherwise slot 260 toward that cell's object
// (false). False when no cell is chosen.
#include "shared/foot.hpp"
// @ref ?Unknown_00548070@UnknownMap8324E0@@QAEHABUCellStruct@@@Z=00548070
// @ref ?unknown_map_8324e0@@3VUnknownMap8324E0@@A=008324e0

bool FootClass::unknown_4cc400(int arg1)
{
    if (unknown_494 == 0) {
        CellStruct cell = unknown_4cc100(arg1);
        if (cell.X != unknown_geometry_k.X || cell.Y != unknown_geometry_k.Y) {
            CellStruct here = Coord_Cell(Center_Coord());
            if (cell.X == here.X && cell.Y == here.Y) {
                return true;
            }
            unknown_slot260((AbstractClass *)unknown_map_8324e0.Unknown_00548070(cell), true);
        }
    }
    return false;
}
