// bool FootClass::unknown_slot309(AbstractClass *target) (0x004CC4D0)
// Whether the cell of a target is free for this unit: the unit itself or
// its radio contact may be there, and for a Spawned type an object that
// carries spawns (+0x238) or is Spawned; an empty cell must pass the cell
// test 0x00478760 and no other landed aircraft may be heading for the same
// target.
#include "shared/foot.hpp"
#include "shared/building_type.hpp"
#include "shared/building_type.hpp"
#include "shared/aircraft.hpp"
#include "shared/techno_type.hpp"
// @ref ?Unknown_0055A660@UnknownMap8324E0@@QAE_NPBUCellStruct@@H@Z=0055a660
// @ref ?Unknown_00548070@UnknownMap8324E0@@QAEHABUCellStruct@@@Z=00548070
// @ref ?unknown_map_8324e0@@3VUnknownMap8324E0@@A=008324e0
// @ref ?Unknown_00471660@UnknownCellClass@@QAEPAVTechnoClass@@ABUPoint2D@@HH@Z=00471660
// @ref ?Unknown_00478760@UnknownCellClass@@QAE_NHHHHHHH@Z=00478760
// @ref ?Contact_With_Whom@RadioClass@@QBEPAVTechnoClass@@H@Z=00636e20

bool FootClass::unknown_slot309(AbstractClass *target)
{
    if (target == 0) {
        return false;
    }
    CellStruct cell = Coord_Cell(target->Center_Coord());
    if (!unknown_map_8324e0.Unknown_0055A660(&cell, 1)) {
        return false;
    }
    TechnoClass *techno = ((UnknownCellClass *)unknown_map_8324e0.Unknown_00548070(cell))->Unknown_00471660(Point2D(0, 0), 0, 0);
    if (techno != 0) {
        if (this != techno && Contact_With_Whom(0) != techno) {
            if (!unknown_slot32()->Spawned || (techno->unknown_238 == 0 && !techno->unknown_slot32()->Spawned)) {
                return false;
            }
        }
    } else {
        if (!((UnknownCellClass *)unknown_map_8324e0.Unknown_00548070(cell))->Unknown_00478760(1, 0, 0, -1, 0, -1, 1)) {
            return false;
        }
        for (int index = 0; index < unknown_AircraftClass_list_a40398.Count(); index++) {
            AircraftClass *aircraft = unknown_AircraftClass_list_a40398[index];
            if (aircraft->unknown_7d && !aircraft->unknown_76 && aircraft->unknown_494 == target && aircraft != this) {
                return false;
            }
        }
    }
    return true;
}
