// static void DisplayClass::Unknown_0049E5E0() (0x0049E5E0)
// Runs 0x004798F0 on every cell of the map.
#include "shared/display.hpp"
// @ref ?unknown_screen_8324e0@@3VUnknownScreen8324E0@@A=008324e0
// @ref ?Unknown_0055A550@UnknownScreen8324E0@@QAEXXZ=0055a550
// @ref ?Unknown_0055A490@UnknownScreen8324E0@@QAEPAVCellClass@@XZ=0055a490
// @ref ?Unknown_004798F0@CellClass@@QAEXXZ=004798f0

void DisplayClass::Unknown_0049E5E0()
{
    unknown_screen_8324e0.Unknown_0055A550();
    for (CellClass *cell = unknown_screen_8324e0.Unknown_0055A490(); cell; cell = unknown_screen_8324e0.Unknown_0055A490()) {
        cell->Unknown_004798F0();
    }
}
