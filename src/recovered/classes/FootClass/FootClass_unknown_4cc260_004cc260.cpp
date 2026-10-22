// bool FootClass::unknown_4cc260(CellStruct &cell, int dx, int dy) (0x004CC260)
// Whether the cell at an offset suits the unit (stored back into cell when
// the map's test 0x0055A660 passes): not a raised spot for a +0x372 unit,
// reachable in the unit's movement zone, unoccupied (slot 101), with land
// type 11 and +0x11E of at least 0x30.
#include "shared/foot.hpp"
#include "shared/techno_type.hpp"
// @ref ?Unknown_0055A660@UnknownMap8324E0@@QAE_NPBUCellStruct@@H@Z=0055a660
// @ref ?Unknown_0055A280@UnknownMap8324E0@@QAEHABUCoordStruct@@@Z=0055a280
// @ref ?Unknown_00568140@UnknownMap8324E0@@QAE_NABUCoordStruct@@@Z=00568140
// @ref ?Unknown_0054F7C0@UnknownMap8324E0@@QAE_NABUCellStruct@@0H_NE1@Z=0054f7c0
// @ref ?Unknown_00548070@UnknownMap8324E0@@QAEHABUCellStruct@@@Z=00548070
// @ref ?unknown_map_8324e0@@3VUnknownMap8324E0@@A=008324e0
// @ref ?unknown_game_mode_a3d298@@3HA=00a3d298

bool FootClass::unknown_4cc260(CellStruct &cell, int dx, int dy)
{
    CellStruct next = cell + CellStruct(dx, dy);
    if (unknown_map_8324e0.Unknown_0055A660(&next, 1)) {
        cell = next;
        if (unknown_game_mode_a3d298 == 0 && unknown_372) {
            int height = unknown_map_8324e0.Unknown_0055A280(CoordStruct(cell.X * 256 + 128, cell.Y * 256 + 128, 0));
            CoordStruct spot = CoordStruct(cell.X * 256 + 128, cell.Y * 256 + 128, height);
            if (unknown_map_8324e0.Unknown_00568140(spot)) {
                return false;
            }
        }
        CellStruct here = Coord_Cell(unknown_slot19(0));
        if (unknown_map_8324e0.Unknown_0054F7C0(here, cell, unknown_slot32()->MovementZone, unknown_slot46(0), 0, 0)) {
            UnknownCellClass *object = (UnknownCellClass *)unknown_map_8324e0.Unknown_00548070(cell);
            if (unknown_slot101((int)object, -1, -1, 0, 1) == 0 && object->unknown_ec == 11 && object->unknown_11e >= 0x30) {
                return true;
            }
        }
    }
    return false;
}
