// void AnimClass::Detach(AbstractClass *target, bool all) (0x00422B20)
// Drops references to a removed object; losing the attached object
// detaches the animation from the map and ends it (slot 71).
#include "shared/anim.hpp"
// @ref ?Unknown_00499A90@UnknownMap8324E0@@QAEXPAVObjectClass@@@Z=00499a90

void AnimClass::Detach(AbstractClass *target, bool all)
{
    ObjectClass::Detach(target, all);
    if (unknown_b4 == target) {
        unknown_map_8324e0.Unknown_00499A90(this);
        unknown_b4 = 0;
        unknown_17b = true;
        unknown_slot71(0);
    }
    if (Class == target) {
        Class = 0;
    }
    if (unknown_15c == target) {
        unknown_15c = 0;
        unknown_slot60();
    }
}
