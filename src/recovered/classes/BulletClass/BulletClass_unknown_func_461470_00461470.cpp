// void BulletClass::unknown_func_461470() (0x00461470)
// Retargets the bullet at the cell under its target (cleared when the
// target is in limbo-like state or the cell is the zero cell).
#include "shared/bullet.hpp"

void BulletClass::unknown_func_461470()
{
    CellStruct cell = Coord_Cell(Target->Center_Coord());
    if (unknown_a40774 == 0 && !Target->unknown_slot21() && (cell.X != unknown_geometry_k.X || cell.Y != unknown_geometry_k.Y)) {
        Target = (AbstractClass *)unknown_map_8324e0.Unknown_00548070(cell);
        return;
    }
    Target = 0;
}
