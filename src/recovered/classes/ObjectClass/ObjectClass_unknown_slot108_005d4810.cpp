// int ObjectClass::unknown_slot108() const (0x005D4810)
#include "shared/object_type.hpp"
// @ref ?unknown_map_8324e0@@3VUnknownMap8324E0@@A=008324e0
// @ref ?Unknown_0055A280@UnknownMap8324E0@@QAEHABUCoordStruct@@@Z=0055a280

int ObjectClass::unknown_slot108() const
{
    CoordStruct coord = Coord;
    int height = Coord.Z - unknown_map_8324e0.Unknown_0055A280(coord);
    if (unknown_79) {
        height -= unknown_geometry_j;
    }
    return height;
}
