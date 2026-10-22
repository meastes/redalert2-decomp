// CoordStruct BuildingTypeClass::unknown_slot27(CoordStruct const &coord) const (0x0045D830)
// The coordinate placed on the ground.
#include "shared/building_type.hpp"
// @ref ?unknown_map_8324e0@@3VUnknownMap8324E0@@A=008324e0
// @ref ?Unknown_0055A280@UnknownMap8324E0@@QAEHABUCoordStruct@@@Z=0055a280

CoordStruct BuildingTypeClass::unknown_slot27(CoordStruct const &coord) const
{
    CoordStruct result = coord;
    result.Z = unknown_map_8324e0.Unknown_0055A280(result);
    return result;
}
