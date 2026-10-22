// bool HouseClass::unknown_func_4e7580(ObjectClass *object, bool arg2) (0x004E7580)
// Releases an object (a unit through 0x007049F0, anything else through its
// cell); forgets it at +0x5308 when it was kept there. With arg2 the marked
// cell at +0x530C is cleared too.
#include "shared/techno.hpp"
#include "shared/unknown_geometry.hpp"

// UnitClass and the cell object as far as this unit calls them (views).
struct UnknownUnitReleaseView {
    bool unknown_func_7049f0();             // 0x007049F0
};
struct UnknownCellView {
    char unknown_00[0x44];
    int unknown_44;                         // +0x44

    bool unknown_func_478720();             // 0x00478720
};
struct UnknownMapCellView {
    bool unknown_func_54aab0(CellStruct const &cell);   // 0x0054AAB0 (on the map; hypothesis)
};


bool HouseClass::unknown_func_4e7580(ObjectClass *object, bool arg2)
{
    bool result = false;
    if (object != 0) {
        if (object->Kind_Of() == 1) {
            result = ((UnknownUnitReleaseView *)object)->unknown_func_7049f0();
            if (result && unknown_5308 == object) {
                unknown_5308 = 0;
            }
        } else {
            CellStruct cell = Coord_Cell(object->Center_Coord());
            if (((UnknownMapCellView *)&unknown_map_8324e0)->unknown_func_54aab0(cell)) {
                result = ((UnknownCellView *)unknown_map_8324e0.Unknown_00548070(cell))->unknown_func_478720();
                if (result && unknown_5308 == object) {
                    unknown_5308 = 0;
                }
            }
        }
        if (arg2 && unknown_530c != unknown_geometry_k) {
            ((UnknownCellView *)unknown_map_8324e0.Unknown_00548070(unknown_530c))->unknown_44 = -1;
            unknown_530c = unknown_geometry_k;
        }
        return result;
    }
    return false;
}
