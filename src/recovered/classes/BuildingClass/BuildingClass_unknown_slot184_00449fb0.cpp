// int BuildingClass::unknown_slot184() (0x00449FB0, slot 184)
// For factory type 7 without the flag at +0x5B3, a 25% chance of the rules
// value at +0xC48; otherwise the techno value.
#include "shared/building.hpp"
// @ref ?unknown_id_source_a3d290@@3PAVUnknownIDSource@@A=00a3d290
// @ref ??RRandom2Class@@QAEHHH@Z=006388a0
// @ref ?unknown_rules_839848@@3PAUUnknownRules839848@@A=00839848
// @ref ?unknown_slot184@TechnoClass@@UAEHXZ=006d30b0

int BuildingClass::unknown_slot184()
{
    if (!unknown_5b3 && unknown_id_source_a3d290->Random()(0, 99) < 25 && Type->Factory == 7) {
        return unknown_rules_839848->unknown_c48;
    }
    return TechnoClass::unknown_slot184();
}
