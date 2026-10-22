// CellStruct const *BuildingTypeClass::unknown_slot36(int arg1) const (0x004588C0)
// The foundation's cell list, or an empty list (the end marker alone).
#include "shared/building_type.hpp"
// @ref _?$S40@?1??unknown_slot36@BuildingTypeClass@@UBEPBUCellStruct@@H@Z@4EA=0084ed78
// @ref _$E41=00458920
// @ref _?unknown_none@?1??unknown_slot36@BuildingTypeClass@@UBEPBUCellStruct@@H@Z@4UUnknownStaticCell@@B=0084edd0
// @ref _atexit=0078298a

CellStruct const *BuildingTypeClass::unknown_slot36(int arg1) const
{
    static UnknownStaticCell const unknown_none(CellStruct(0x7FFF, 0x7FFF));
    if (FoundationData) {
        return FoundationData;
    }
    return &unknown_none.Cell;
}
