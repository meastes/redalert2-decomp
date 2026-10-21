// int ObjectClass::unknown_func_5d46b0() const (0x005D46B0)
#include "shared/object_type.hpp"
// @ref ?unknown_rules_839848@@3PAUUnknownRules839848@@A=00839848

int ObjectClass::unknown_func_5d46b0() const
{
    if (Health_Ratio() <= unknown_rules_839848->unknown_1370 && Strength > 0) {
        return 0;
    }
    if (Health_Ratio() > unknown_rules_839848->unknown_1370 && Health_Ratio() <= unknown_rules_839848->unknown_1368) {
        return 1;
    }
    return 2;
}
