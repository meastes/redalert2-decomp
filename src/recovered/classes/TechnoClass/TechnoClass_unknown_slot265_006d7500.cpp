// void TechnoClass::unknown_slot265() (0x006D7500, slot 265)
// Map call 0x00631AF0 with +0x1A0/+0x1A4; clears unknown_37b.
#include "shared/techno.hpp"
// @ref ?Unknown_00631AF0@UnknownMap8324E0@@QAEXPAVObjectClass@@HH@Z=00631af0
// @ref ?unknown_map_8324e0@@3VUnknownMap8324E0@@A=008324e0

void TechnoClass::unknown_slot265()
{
    unknown_map_8324e0.Unknown_00631AF0(this, unknown_1a0, unknown_1a4);
    unknown_37b = false;
}
