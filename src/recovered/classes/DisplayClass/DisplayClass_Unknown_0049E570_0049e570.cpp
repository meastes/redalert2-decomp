// void DisplayClass::Unknown_0049E570() (0x0049E570)
// After 0x00529720, runs 0x004790F0 (0, 0x10000, 0, 1000, 1000, 1000) on every
// cell of the map with 0x00A6FA2C cleared, then asks for a full redraw.
#include "shared/display.hpp"
// @ref ?Unknown_00529720@MapClass@@QAEXXZ=00529720
// @ref ?unknown_screen_8324e0@@3VUnknownScreen8324E0@@A=008324e0
// @ref ?Unknown_0055A550@UnknownScreen8324E0@@QAEXXZ=0055a550
// @ref ?Unknown_0055A490@UnknownScreen8324E0@@QAEPAVCellClass@@XZ=0055a490
// @ref ?Unknown_004790F0@CellClass@@QAEXHHHHHH@Z=004790f0
// @ref ?unknown_int_a6fa2c@@3HA=00a6fa2c

extern int unknown_int_a6fa2c;      // 0x00A6FA2C

void DisplayClass::Unknown_0049E570()
{
    Unknown_00529720();
    unknown_screen_8324e0.Unknown_0055A550();
    CellClass *cell = unknown_screen_8324e0.Unknown_0055A490();
    unknown_int_a6fa2c = 0;
    while (cell) {
        cell->Unknown_004790F0(0, 0x10000, 0, 1000, 1000, 1000);
        cell = unknown_screen_8324e0.Unknown_0055A490();
    }
    Flag_To_Redraw(true);
}
