// void RadarClass::Unknown_00631ED0() (0x00631ED0)
// Builds the radar after a load: forgets the old surfaces, buffers and
// table (their pointers are stale), makes a new tracking table, refits the
// radar to the map (slot 29) and its surfaces (0x00630A00), clears the
// +0x37B flag of the listed objects, and finishes a pending switch from
// mode 3 (state 5, then the kept mode).
#include "shared/radar.hpp"
#include "shared/object.hpp"
// @ref ?unknown_screen_8324e0@@3VUnknownScreen8324E0@@A=008324e0
// @ref ?unknown_slot29@RadarClass@@UAEXABVRect@@@Z=00630840
// @ref ?Unknown_00630A00@RadarClass@@QAEXXZ=00630a00
// @ref ?unknown_vector_a40c20@@3V?$DynamicVectorClass@PAUUnknownRadarObject37B@@@@A=00a40c20
// @ref ?Unknown_00633000@RadarClass@@QAEXH_N@Z=00633000
// @ref ?unknown_rules_839848@@3PAUUnknownRules839848@@A=00839848
// @ref ?Unknown_0053D820@UnknownRulesThemeView@@QAEXXZ=0053d820

void RadarClass::Unknown_00631ED0()
{
    unknown_1218 = 0;
    unknown_121c = 0;
    unknown_1238.unknown_00 = 0;
    unknown_1254 = 0;
    unknown_1270 = 0;
    unknown_1254 = New_Tracking_Table(256, 10);
    RadarClass *map = (RadarClass *)&unknown_screen_8324e0;
    map->RadarClass::unknown_slot29(map->MapLocalSize);
    Unknown_00630A00();
    for (int index = 0; index < unknown_vector_a40c20.Count(); index++) {
        unknown_vector_a40c20[index]->unknown_37b = false;
    }
    if (unknown_14ac == 3) {
        unknown_14a8 = 5;
        Unknown_00633000(unknown_14b0, false);
        unknown_rules_839848->unknown_000->Unknown_0053D820();
    }
}
