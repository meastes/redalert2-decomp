// int XSurface::Unknown_Slot19(int, int, int, int, int, int) (0x00773EA0, slot 19)
// Not implemented by the generic surface: returns 0.
// Unresolved: purpose and argument types (only the 6 stack arguments are
// evidenced, by ret 0x18); DSurface overrides some of these slots.
#include "shared/surface.hpp"

int XSurface::Unknown_Slot19(int, int, int, int, int, int)
{
    return 0;
}
