// AbstractClass *ObjectClass::unknown_slot105() (0x005D51E0)
#include "shared/object_type.hpp"
// @ref ?unknown_map_8324e0@@3VUnknownMap8324E0@@A=008324e0
// @ref ?Cell_At@UnknownMap8324E0@@QAEAAVUnknownPlacementCellView@@ABUCoordStruct@@@Z=00548000

AbstractClass *ObjectClass::unknown_slot105()
{
    CoordStruct coord = Coord;
    (int)&unknown_map_8324e0.Cell_At(coord);
    coord = Coord;
    return (AbstractClass *)(int)&unknown_map_8324e0.Cell_At(coord);   // the cell object (hypothesis)
}
