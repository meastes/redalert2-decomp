// int AircraftClass::unknown_slot134() (0x00415300, slot 134)
// Without +0x494: target the cell the map finds on the house's edge (+0x128,
// 0 when out of range) unless it finds none. With +0x494: clear the target
// once slot 105 answers it. Always 3.
#include "shared/aircraft.hpp"
// @ref ?unknown_map_8324e0@@3VUnknownMap8324E0@@A=008324e0
// @ref ?Unknown_0049A700@UnknownMap8324E0@@QAE?AUCellStruct@@HABU2@0HHH@Z=0049a700
// @ref ?Unknown_00548070@UnknownMap8324E0@@QAEHABUCellStruct@@@Z=00548070
// @ref _unknown_geometry_k=0083c478

int AircraftClass::unknown_slot134()
{
    if (unknown_494 == 0) {
        int edge = House->unknown_128;
        if (edge < 0 || edge > 3) {
            edge = 0;
        }
        CellStruct cell = unknown_map_8324e0.Unknown_0049A700(edge, unknown_geometry_k, unknown_geometry_k, 4, 1, 0);
        if (cell.X != unknown_geometry_k.X || cell.Y != unknown_geometry_k.Y) {
            unknown_slot260((AbstractClass *)unknown_map_8324e0.Unknown_00548070(cell), 1);
            return 3;
        }
    } else if (unknown_494 == unknown_slot105()) {
        unknown_slot260(0, 1);
    }
    return 3;
}
