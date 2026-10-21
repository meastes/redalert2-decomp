// CellStruct const *AircraftTypeClass::unknown_slot36(int arg1) const (0x0041BF20)
// The occupation list: the origin cell and the end marker.
#include "shared/aircraft_type.hpp"
// @ref _?$S40@?1??unknown_slot36@AircraftTypeClass@@UBEPBUCellStruct@@H@Z@4EA=0083c51c
// @ref _$E41=0041bf80
// @ref _?unknown_list@?1??unknown_slot36@AircraftTypeClass@@UBEPBUCellStruct@@H@Z@4QBUUnknownStaticCell@@B=0083c528
// @ref _atexit=0078298a

CellStruct const *AircraftTypeClass::unknown_slot36(int arg1) const
{
    static UnknownStaticCell const unknown_list[] = {CellStruct(0, 0), CellStruct(0x7FFF, 0x7FFF)};
    return &unknown_list[0].Cell;
}
