// int ObjectClass::unknown_slot29() const (0x005D2BC0)
#include "shared/object_type.hpp"
// @ref ?unknown_rules_839848@@3PAUUnknownRules839848@@A=00839848

int ObjectClass::unknown_slot29() const
{
    if (!unknown_slot21()) {
        return 2;
    }
    return (unknown_slot108() >= unknown_rules_839848->unknown_378) + 3;
}
