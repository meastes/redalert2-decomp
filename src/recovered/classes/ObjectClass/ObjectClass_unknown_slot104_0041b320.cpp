#include "shared/object.hpp"

CellStruct ObjectClass::unknown_slot104() const
{
    CellStruct cell;
    cell.X = Coord.X / 256;
    cell.Y = Coord.Y / 256;
    return cell;
}
