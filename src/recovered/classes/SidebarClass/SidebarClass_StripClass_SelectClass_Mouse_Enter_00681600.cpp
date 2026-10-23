#include "shared/mouse_class.hpp"
#include "shared/map_view.hpp"
// @ref ?Map@@3VMouseClass@@A=008324e0

extern bool unknown_flag_abcd84;                        // 0x00ABCD84

void SidebarClass::StripClass::SelectClass::Mouse_Enter()
{
    unknown_8399b0->Unknown_006EB810();
    unknown_8399b0->Unknown_006EB800(0);
    unknown_34 = true;
    Strip->unknown_38 = true;
    Map.Flag_To_Redraw(false);
    Map.unknown_4ee3 = true;
    unknown_flag_abcd84 = true;
}
