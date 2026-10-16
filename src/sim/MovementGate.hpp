// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "sim/UnitDiscovery.hpp"
#include "sim/TerrainOccupation.hpp"
#include <span>
namespace ra2 {
struct MovementGateHouse {int index=-1;std::uint32_t allies=0;};
struct MovementGateObject {
    // Actual Abstract kind values: Unit=1, Building=6, Terrain=36 (0x24).
    int kind=1,next=-1,owner=-1;
    std::uint8_t gate=0,animation18=0,animation19=0;
    UnitDiscoveryActor mission;
    int statusA8=0,lastAC=0,timerStart=0,timerPadding=0,timerRemaining=0;
};
struct MovementGateCell {TerrainCellPoint point;int head=-1;};
// Logical ids retain pointer identity; -1 denotes null. Observers are read-only.
// Initial map/type/House/mission/animation records and both opaque temporary
// timer padding values are supplied, not original construction/startup results.
struct MovementGateWorld {
    std::map<int,MovementGateHouse> houses;
    std::map<int,MovementGateObject> objects;
    std::map<int,MovementGateCell> cells;
    std::span<const int> slots;
    int fallbackCell=-1,tick=0,setPadding=0,commencePadding=0;
    std::function<void(char,int)> trace;
    std::function<void(int,int)> kindResult;
    std::function<void(int,int,int,std::uint32_t)> store;
    std::function<void(TerrainCellPoint)> fallbackStore;
};
// Complete House/object alliance and allied/nonallied Building gate helpers.
bool movementGateAllied(int house,int object,MovementGateWorld&);
bool makeMovementGateTraversable(int object,MovementGateWorld&);
bool movementGateTraversable(int object,MovementGateWorld&);
// Complete map gate interaction, not a generic Cell reservation. Only primary
// residents are traversed; nonallied closed gates do not themselves return false.
// Other admission/occupancy decisions and gate animation progression are separate.
bool checkMovementGates(int mover,TerrainCellPoint,MovementGateWorld&);
}
