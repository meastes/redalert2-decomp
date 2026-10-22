// int __stdcall unknown_cell_byte_11c(CoordStruct const &coord) -- 0x006A7110
// Purpose: the byte at +0x11C of the cell at coord (0x00548000).
// Assumptions: what the cell byte holds is unknown.
#include "shared/coord.hpp"
// @ref ?Unknown_00548000@UnknownMap_006a7110@@QAEPAUUnknownCell_006a7110@@ABUCoordStruct@@@Z=00548000
// @ref ?unknown_map_8324e0@@3UUnknownMap_006a7110@@A=008324e0

struct UnknownCell_006a7110 {
    char unknown_000[0x11C];
    unsigned char unknown_11c;              // +0x11C
};
struct UnknownMap_006a7110 {
    UnknownCell_006a7110 *Unknown_00548000(CoordStruct const &coord);   // 0x00548000
};
extern UnknownMap_006a7110 unknown_map_8324e0;

int __stdcall unknown_cell_byte_11c(CoordStruct const &coord)
{
    return unknown_map_8324e0.Unknown_00548000(coord)->unknown_11c;
}
