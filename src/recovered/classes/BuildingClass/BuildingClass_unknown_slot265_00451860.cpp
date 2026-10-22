// void BuildingClass::unknown_slot265() (0x00451860, slot 265)
// Calls the map's Unknown_00631AF0 for each foundation offset of the type, then sets
// unknown_37b to false.
#include "shared/building.hpp"
// @ref ?unknown_map_8324e0@@3VUnknownMap8324E0@@A=008324e0
// @ref ?Unknown_006328D0@UnknownMap8324E0@@QAEPAV?$DynamicVectorClass@UPoint2D@@@@PAVBuildingTypeClass@@@Z=006328d0

void BuildingClass::unknown_slot265()
{
    DynamicVectorClass<Point2D> *offsets = unknown_map_8324e0.Unknown_006328D0(Type);
    for (int index = 0; index < offsets->Count(); index++) {
        Point2D cell = Point_Sum((*offsets)[index], unknown_cell_1a0());
        unknown_map_8324e0.Unknown_00631AF0(this, cell.X, cell.Y);
    }
    unknown_37b = false;
}
