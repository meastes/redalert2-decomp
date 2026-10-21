// CellStruct MapClass::Unknown_00547F30(CellStruct const &cell) (0x00547F30)
// Unknown_00547DF0 for cells.
#include "shared/map.hpp"

CellStruct MapClass::Unknown_00547F30(CellStruct const &cell)
{
    Point2D point = Unknown_00547DF0(Point2D(cell.X, cell.Y));
    return CellStruct(point.X, point.Y);
}
