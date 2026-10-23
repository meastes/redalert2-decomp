// int FootClass::unknown_slot27(CellStruct const *cell, bool arg2, int arg3) (0x004CC650)
// TechnoClass's answer, except that at the centre of the cell (raised to
// the ground and by a bridge's height) passing the map test 0x00568140 a
// nonzero answer becomes 2, or 1 for a MoveToShroud type when the map test
// 0x0055A660 holds and the answer is not 0x33.
#include "shared/foot.hpp"
#include "shared/locomotion.hpp"
#include "shared/techno_type.hpp"
// @ref ?unknown_slot27@TechnoClass@@UAEHPBUCellStruct@@_NH@Z=006ccce0
// @ref ?Unknown_0055A280@UnknownMap8324E0@@QAEHABUCoordStruct@@@Z=0055a280
// @ref ?Cell_At@UnknownMap8324E0@@QAEAAVUnknownPlacementCellView@@ABUCoordStruct@@@Z=00548000
// @ref ?Unknown_00568140@UnknownMap8324E0@@QAE_NABUCoordStruct@@@Z=00568140
// @ref ?Unknown_0055A660@UnknownMap8324E0@@QAE_NPBUCellStruct@@H@Z=0055a660
// @ref ?unknown_map_8324e0@@3VUnknownMap8324E0@@A=008324e0

int FootClass::unknown_slot27(CellStruct const *cell, bool arg2, int arg3)
{
    int result = TechnoClass::unknown_slot27(cell, arg2, arg3);
    CoordStruct coord(cell->X * 256 + 128, cell->Y * 256 + 128, 0);
    coord.Z = unknown_map_8324e0.Unknown_0055A280(coord);
    if (Loco_Cell(coord)->Flags & 0x100) {
        coord.Z += unknown_geometry_j;
    }
    if (unknown_map_8324e0.Unknown_00568140(coord) && result != 0) {
        if (unknown_slot32()->MoveToShroud && unknown_map_8324e0.Unknown_0055A660(cell, 1)) {
            if (result != 0x33) {
                return 1;
            }
        } else {
            return 2;
        }
    }
    return result;
}
