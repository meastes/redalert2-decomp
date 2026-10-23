// CellStruct const *AnimClass::unknown_slot64(int arg1) (0x00421520)
// No cell: a function-local static (0x7FFF, 0x7FFF).
#include "shared/anim.hpp"
// @ref _atexit=0078298a
// @ref _?$S40@?1??unknown_slot64@AnimClass@@UAEPBUCellStruct@@H@Z@4EA=0084c6c0
// @ref _?unknown_none@?1??unknown_slot64@AnimClass@@UAEPBUCellStruct@@H@Z@4UUnknownStaticCell@@B=0084c6b0

CellStruct const *AnimClass::unknown_slot64(int arg1)
{
    static UnknownStaticCell const unknown_none(CellStruct(0x7FFF, 0x7FFF));
    return &unknown_none.Cell;
}
