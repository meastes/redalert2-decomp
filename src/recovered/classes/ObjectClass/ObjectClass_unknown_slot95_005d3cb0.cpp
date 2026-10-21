// int ObjectClass::unknown_slot95(int arg1, int arg2, int arg3) (0x005D3CB0)
#include "shared/object_type.hpp"
// @ref ?unknown_rules_839848@@3PAUUnknownRules839848@@A=00839848

int ObjectClass::unknown_slot95(int arg1, int arg2, int arg3)
{
    switch (arg2) {
    case 0x22:
        if (Health_Ratio() < unknown_rules_839848->unknown_1360) {
            return 1;
        }
        return 10;
    case 0x0D:
        unknown_slot71(2);
        return 1;
    }
    return 0;
}
