// CoordStruct UnknownOwner_00611610::unknown_center() const -- 0x00611610
// Purpose: the coordinate 0x00610980 derives from the cell value at +0x38.
// Assumptions: owner unidentified (Planning area); 0x00610980 is a
// __fastcall returning a CoordStruct for a cell (hypothesis).
#include "shared/coord.hpp"
// @ref ?unknown_cell_coord_610980@@YI?AUCoordStruct@@ABUCellStruct@@@Z=00610980

CoordStruct __fastcall unknown_cell_coord_610980(CellStruct const &cell);   // 0x00610980

struct UnknownOwner_00611610 {
    char unknown_00[0x38];
    CellStruct unknown_38;                  // +0x38
    CoordStruct unknown_center() const;
};

CoordStruct UnknownOwner_00611610::unknown_center() const
{
    CoordStruct coord = unknown_cell_coord_610980(unknown_38);
    return coord;
}
