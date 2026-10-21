// bool XSurface::Unknown_Slot20(int, int, int, int) (0x00773EB0, slot 20)
// Not implemented by the generic surface: returns false.
// Unresolved: purpose and argument types (only the 4 stack arguments are
// evidenced, by ret 0x10); DSurface overrides some of these slots.
#include "shared/surface.hpp"

bool XSurface::Unknown_Slot20(int, int, int, int)
{
    return false;
}
