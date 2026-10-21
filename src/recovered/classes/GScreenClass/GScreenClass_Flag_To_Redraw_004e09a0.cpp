// void GScreenClass::Flag_To_Redraw(int complete) (0x004E09A0, slot 14)
// Marks the tactical view dirty; a nonzero request is remembered unless a
// complete redraw is already pending, and the screen object is notified.
#include "shared/gscreen.hpp"
// @ref ?unknown_tactical_83996c@@3PAVTactical@@A=0083996c
// @ref ?unknown_screen_8324e0@@3VUnknownScreen8324E0@@A=008324e0
// @ref ?Unknown_0055ACC0@UnknownScreen8324E0@@QAEXXZ=0055acc0

void GScreenClass::Flag_To_Redraw(int complete)
{
    if (unknown_tactical_83996c != 0) {
        unknown_tactical_83996c->unknown_d7d = true;
    }
    if (complete) {
        if (IsToRedraw != 2) {
            IsToRedraw = complete;
        }
        unknown_screen_8324e0.Unknown_0055ACC0();
    }
}
