// CellStruct const *BulletClass::unknown_slot64(int arg1) (0x0045F690)
// Always the "no cell" value (0x7FFF, 0x7FFF), a function-local static like
// ObjectClass::unknown_slot64's.
#include "shared/bullet.hpp"

CellStruct const *BulletClass::unknown_slot64(int arg1)
{
    static UnknownStaticCell const unknown_none(CellStruct(0x7FFF, 0x7FFF));
    return &unknown_none.Cell;
}
