// void ObjectClass::unknown_slot109(int height) (0x005D4860)
#include "shared/object_type.hpp"
// @ref ?unknown_map_8324e0@@3VUnknownMap8324E0@@A=008324e0
// @ref ?Unknown_0055A280@UnknownMap8324E0@@QAEHABUCoordStruct@@@Z=0055a280

void ObjectClass::unknown_slot109(int height)
{
    if (unknown_79) {
        height += unknown_geometry_j;
    }
    if (unknown_74) {
        unknown_slot71(0);
        CoordStruct coord = Coord;
        Coord.Z = unknown_map_8324e0.Unknown_0055A280(coord) + height;
        unknown_slot71(1);
    } else {
        CoordStruct coord = Coord;
        Coord.Z = unknown_map_8324e0.Unknown_0055A280(coord) + height;
    }
}
