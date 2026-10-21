// CoordStruct UnitTypeClass::unknown_slot27(CoordStruct const &coord) const (0x0070B320)
// The coordinate, raised to the ground height when below it.
#include "shared/unit_type.hpp"
// @ref ?unknown_map_8324e0@@3VUnknownMap8324E0@@A=008324e0
// @ref ?Unknown_0055A280@UnknownMap8324E0@@QAEHABUCoordStruct@@@Z=0055a280

CoordStruct UnitTypeClass::unknown_slot27(CoordStruct const &coord) const
{
    CoordStruct result = coord;
    if (result.Z < unknown_map_8324e0.Unknown_0055A280(result)) {
        result.Z = unknown_map_8324e0.Unknown_0055A280(result);
    }
    return result;
}
