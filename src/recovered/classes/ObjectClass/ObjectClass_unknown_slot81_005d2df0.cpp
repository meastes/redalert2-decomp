// void ObjectClass::unknown_slot81() (0x005D2DF0)
#include "shared/object_type.hpp"
// @ref ?unknown_map_8324e0@@3VUnknownMap8324E0@@A=008324e0
// @ref ?Unknown_0049EC40@UnknownMap8324E0@@QAEPAVObjectClass@@XZ=0049ec40
// @ref ?Unknown_0049EC60@UnknownMap8324E0@@QAEXPAVObjectClass@@@Z=0049ec60
// @ref ?unknown_objects_a40c60@@3V?$DynamicVectorClass@PAVObjectClass@@@@A=00a40c60

void ObjectClass::unknown_slot81()
{
    if (unknown_77) {
        unknown_objects_a40c60.Delete(this);
        unknown_77 = false;
        if (unknown_map_8324e0.Unknown_0049EC40() == this) {
            unknown_map_8324e0.Unknown_0049EC60(0);
        }
    }
}
