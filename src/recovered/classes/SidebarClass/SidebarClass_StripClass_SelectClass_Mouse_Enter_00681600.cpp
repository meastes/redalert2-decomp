#include "shared/mouse_class.hpp"

extern MouseClass unknown_mouse_8324e0;                 // 0x008324E0 the screen
extern bool unknown_flag_abcd84;                        // 0x00ABCD84

void SidebarClass::StripClass::SelectClass::Mouse_Enter()
{
    unknown_8399b0->Unknown_006EB810();
    unknown_8399b0->Unknown_006EB800(0);
    unknown_34 = true;
    Strip->unknown_38 = true;
    unknown_mouse_8324e0.Flag_To_Redraw(false);
    unknown_mouse_8324e0.unknown_4ee3 = true;
    unknown_flag_abcd84 = true;
}
