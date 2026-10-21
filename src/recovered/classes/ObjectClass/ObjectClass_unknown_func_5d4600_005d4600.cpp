// int ObjectClass::unknown_func_5d4600() const (0x005D4600)
#include "shared/object_type.hpp"
// @ref ?unknown_rules_839848@@3PAUUnknownRules839848@@A=00839848

int ObjectClass::unknown_func_5d4600() const
{
    if (Health_Ratio() > unknown_rules_839848->unknown_1370 && Health_Ratio() <= unknown_rules_839848->unknown_1368) {
        return 1;
    }
    return 0;
}
