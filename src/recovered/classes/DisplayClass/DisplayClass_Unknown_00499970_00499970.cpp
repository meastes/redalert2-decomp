// void DisplayClass::Unknown_00499970(CellStruct const &cell, bool set) (0x00499970)
// Sets (or clears) flag 4 of every cell of the list at +0x1188 placed at
// the given cell, for the cells on the map.
#include "shared/display.hpp"
#include "shared/map_cell.hpp"
// @ref ?unknown_cell_852610@@3UCellStruct@@A=00852610
// @ref ?Unknown_0054AAB0@MapClass@@QAE_NABUCellStruct@@@Z=0054aab0
// @ref ??AMapClass@@QAEAAVCellClass@@ABUCellStruct@@@Z=00548070

void DisplayClass::Unknown_00499970(CellStruct const &cell, bool set)
{
    if (cell.X == unknown_cell_852610.X && cell.Y == unknown_cell_852610.Y) {
        return;
    }
    CellStruct const *offset = unknown_1188;
    while (offset->X != 0x7FFF || offset->Y != 0x7FFF) {
        CellStruct target = cell + *offset++;
        if (Unknown_0054AAB0(target)) {
            CellClass &target_cell = (*this)[target];
            if (set) {
                target_cell.unknown_12c |= 4;
            } else {
                target_cell.unknown_12c &= ~4;
            }
        }
    }
}
