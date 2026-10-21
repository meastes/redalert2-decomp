// CoordStruct BulletTypeClass::unknown_slot27(CoordStruct const &coord) const (0x00464E00)
// The coordinate, raised above the ground height when it is not above it.
#include "shared/bullet_type.hpp"

CoordStruct BulletTypeClass::unknown_slot27(CoordStruct const &coord) const
{
    CoordStruct result = coord;
    if (result.Z <= unknown_map_8324e0.Unknown_0055A280(result)) {
        result.Z = unknown_map_8324e0.Unknown_0055A280(result) + 1;
    }
    return result;
}
