// int TechnoClass::unknown_slot184() (0x006D30B0, slot 184)
// The crew a Crewed techno leaves: the rules' +0xC50 or +0xC54 by the
// owner's +0x130 (else +0xC44); +0xC44 for houses without a side, and with
// a 15% chance for armed technos.
#include "shared/techno.hpp"
#include "shared/house_type.hpp"
// @ref ?unknown_rules_839848@@3PAUUnknownRules839848@@A=00839848
// @ref ?unknown_id_source_a3d290@@3PAVUnknownIDSource@@A=00a3d290
// @ref ??RRandom2Class@@QAEHHH@Z=006388a0

int TechnoClass::unknown_slot184()
{
    if (!unknown_slot32()->Crewed) {
        return 0;
    }
    int crew;
    int side = House->unknown_130;
    if (side == 0) {
        crew = unknown_rules_839848->unknown_c50;
    } else if (side == 1) {
        crew = unknown_rules_839848->unknown_c54;
    } else {
        crew = unknown_rules_839848->unknown_c44;
    }
    if (House->Type->Side != -1) {
        if (unknown_slot163() && unknown_id_source_a3d290->Random()(0, 99) < 15) {
            crew = unknown_rules_839848->unknown_c44;
        }
    } else {
        crew = unknown_rules_839848->unknown_c44;
    }
    return crew;
}
