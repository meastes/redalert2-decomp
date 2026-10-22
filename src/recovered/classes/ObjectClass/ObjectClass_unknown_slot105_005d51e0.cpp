// AbstractClass *ObjectClass::unknown_slot105() (0x005D51E0)
#include "shared/object_type.hpp"
// @ref ?unknown_map_8324e0@@3VUnknownMap8324E0@@A=008324e0
// @ref ?Unknown_00548000@UnknownMap8324E0@@QAEHABUCoordStruct@@@Z=00548000

AbstractClass *ObjectClass::unknown_slot105()
{
    CoordStruct coord = Coord;
    unknown_map_8324e0.Unknown_00548000(coord);
    coord = Coord;
    return (AbstractClass *)unknown_map_8324e0.Unknown_00548000(coord);   // the cell object (hypothesis)
}
