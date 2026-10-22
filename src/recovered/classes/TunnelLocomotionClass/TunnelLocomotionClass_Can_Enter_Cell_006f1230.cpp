// int __stdcall TunnelLocomotionClass::Can_Enter_Cell(CellStruct cell) (0x006F1230, ILocomotion 7)
// Refused (7) where the cell object's 0x0047C200 fails, unless the flag at
// 0x00A40D13 is set.
#include "shared/tunnel_locomotion.hpp"
// @ref ?unknown_flag_a40d13@@3_NA=00a40d13
// @ref ?unknown_map_8324e0@@3VUnknownMap8324E0@@A=008324e0
// @ref ?Unknown_00548070@UnknownMap8324E0@@QAEHABUCellStruct@@@Z=00548070
// @ref ?unknown_47c200@UnknownLocoCellObject@@QAE_NXZ=0047c200

int __stdcall TunnelLocomotionClass::Can_Enter_Cell(CellStruct cell)
{
    if (!unknown_flag_a40d13) {
        CellStruct copy(cell.X, cell.Y);
        if (!Loco_Cell_At(copy)->unknown_47c200()) {
            return 7;
        }
    }
    return 0;
}
