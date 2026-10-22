#include "shared/sidebar_screen.hpp"
// @ref ?unknown_mouse_8324e0@@3VMouseClass@@A=008324e0
void SidebarClass::Unknown_0067DC00(int index)
{
    int delay = 10 - Frame % 10;
    unknown_buttons_ab9508[index].Unknown_006752D0(10, delay, (Frame + delay) / 10 % 2 == 0);
    unknown_mouse_8324e0.unknown_4ee3 = true;
    unknown_mouse_8324e0.Flag_To_Redraw(false);
}
