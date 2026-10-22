// ?Set_Rad_Level@RadSiteClass@@QAEXH@Z (0x006375B0)
// Radiation level; the duration is level times the rules multiple.
#include "shared/radsite.hpp"
// @ref ?unknown_rules_839848@@3PAURadSiteRules@@A=00839848

void RadSiteClass::Set_Rad_Level(int level)
{
    RadLevel = level;
    RadTimeLeft = RadDuration = unknown_rules_839848->RadDurationMultiple * level;
}
