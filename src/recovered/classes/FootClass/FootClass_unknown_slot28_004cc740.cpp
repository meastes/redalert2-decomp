// int FootClass::unknown_slot28(ObjectClass *object, int arg2) (0x004CC740)
// TechnoClass's answer, except that at a ground-level spot of the object
// (raised by a bridge's height) that passes the map test 0x00568140, in a
// game mode of 0, a nonzero answer becomes 1 for a MoveToShroud type and 2
// otherwise.
#include "shared/foot.hpp"
#include "shared/locomotion.hpp"
#include "shared/techno_type.hpp"
// @ref ?unknown_slot28@TechnoClass@@UAEHPAVObjectClass@@H@Z=006cc5d0
// @ref ?Unknown_0055A280@UnknownMap8324E0@@QAEHABUCoordStruct@@@Z=0055a280
// @ref ?Cell_At@UnknownMap8324E0@@QAEAAVUnknownPlacementCellView@@ABUCoordStruct@@@Z=00548000
// @ref ?Unknown_00568140@UnknownMap8324E0@@QAE_NABUCoordStruct@@@Z=00568140
// @ref ?unknown_map_8324e0@@3VUnknownMap8324E0@@A=008324e0
// @ref ?unknown_game_mode_a3d298@@3HA=00a3d298

int FootClass::unknown_slot28(ObjectClass *object, int arg2)
{
    int result = TechnoClass::unknown_slot28(object, arg2);
    CoordStruct coord = object->Center_Coord();
    coord.Z = unknown_map_8324e0.Unknown_0055A280(coord);
    if (Loco_Cell(coord)->Flags & 0x100) {
        coord.Z += unknown_geometry_j;
    }
    if (unknown_map_8324e0.Unknown_00568140(coord) && result != 0 && unknown_game_mode_a3d298 == 0) {
        return unknown_slot32()->MoveToShroud ? 1 : 2;
    }
    return result;
}
