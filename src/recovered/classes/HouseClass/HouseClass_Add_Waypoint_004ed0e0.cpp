// void HouseClass::Add_Waypoint(int waypoint) (0x004ED0E0)
#include "shared/techno.hpp"

void HouseClass::Add_Waypoint(int waypoint)
{
    Make_Waypoint_Path(unknown_154);
    WaypointPaths[unknown_154]->Add_Waypoint(waypoint);
}
