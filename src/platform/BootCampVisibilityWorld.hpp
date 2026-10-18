// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "assets/MissionDefinition.hpp"
#include "assets/MutableUnitMap.hpp"
#include "assets/VisibilityData.hpp"
#include "platform/BootCampMissionWorld.hpp"
#include "sim/CellVisibilityState.hpp"
#include "sim/VisibilityStartup.hpp"
#include <map>

namespace ra2 {
// Bounded shared owner for actual Day1 Cells and the two objective structures.
// It composes recovered mask/change/discovery kernels. Initial visibility bytes,
// redraw/refresh effects and invocation scheduling remain explicit adapters.
class BootCampVisibilityWorld {
public:
    struct State {
        std::size_t residentCount=0,reveals=0,maskCalls=0,mapQueries=0,fallbackStores=0;
        std::size_t redraws=0,discoveryParents=0,cellNotifications=0,discoveredResidents=0,refreshes=0;
        int lastCell=-1,lastResident=-1,currentHouse=-1;
        TerrainCellPoint fallbackPoint{};
    };
private:
    struct Resident {int actorKey=0,next=-1;std::uint8_t flags14=1;Coord coordinates;};
    VisibilityStartup startup_;
    VisibilityData data_;
    std::vector<CellVisibilityState> cells_;
    std::vector<CellVisibilityState*> table_;
    CellVisibilityState fallback_;
    std::map<int,Resident> residents_;
    BootCampMissionWorld& mission_;
    State state_;
    CellVisibilityState& cell(TerrainCellPoint);
    const CellVisibilityState& identity(int) const;
public:
    BootCampVisibilityWorld(const MissionDefinition&,const MutableUnitMap&,BootCampMissionWorld&,VisibilityData);
    BootCampVisibilityWorld(const BootCampVisibilityWorld&)=delete;
    BootCampVisibilityWorld& operator=(const BootCampVisibilityWorld&)=delete;
    bool reveal(TerrainCellPoint,int house,std::uint32_t refreshRules=0);
    int currentHouse()const{return state_.currentHouse;}
    const VisibilityStartup& startup()const{return startup_;}
    const CellVisibilityState& at(TerrainCellPoint point)const;
    State state()const{return state_;}
};
}
