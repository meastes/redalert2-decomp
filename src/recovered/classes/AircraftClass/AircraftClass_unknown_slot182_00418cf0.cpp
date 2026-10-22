// int AircraftClass::unknown_slot182(AbstractClass *object, CellStruct *cell) (0x00418CF0, slot 182)
// Looks for a cell next to the aircraft (facings in table order) that is
// on the map and either object's cell or passes the cell's test
// (0x00478760); leaves it in *cell (the last one tried otherwise; the zero
// cell before the search). Always 0.
#include "shared/aircraft.hpp"
// @ref _unknown_geometry_k=0083c478
// @ref ?unknown_facings_7ce4c8@@3QBHB=007ce4c8
// @ref ?AdjacentCell@@3QBUCellStruct@@B=00851a70
// @ref ?unknown_map_8324e0@@3VUnknownMap8324E0@@A=008324e0
// @ref ?Unknown_0054AAB0@UnknownMap8324E0@@QAE_NABUCellStruct@@@Z=0054aab0
// @ref ?Unknown_00548070@UnknownMap8324E0@@QAEHABUCellStruct@@@Z=00548070
// @ref ?Unknown_00478760@CellClass@@QAE_NHHHHHHH@Z=00478760

int AircraftClass::unknown_slot182(AbstractClass *object, CellStruct *cell)
{
    *cell = unknown_geometry_k;
    CellStruct center = Coord_Cell(Center_Coord());
    for (int index = 0; index < 8; index++) {
        *cell = Adjacent_Cell(CellStruct(center), unknown_facings_7ce4c8[index]);
        if (unknown_map_8324e0.Unknown_0054AAB0(*cell)) {
            CellStruct here = Coord_Cell(object->Center_Coord());
            if (here.X == cell->X && here.Y == cell->Y) {
                break;
            }
            if (((CellClass *)unknown_map_8324e0.Unknown_00548070(*cell))->Unknown_00478760(0, 0, 0, -1, 0, -1, 1)) {
                break;
            }
        }
    }
    return 0;
}
