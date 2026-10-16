// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "sim/MovementGate.hpp"
#include <optional>
namespace ra2 {
struct UnitAdmissionCell {
    std::int16_t registry=-1;
    std::int8_t level=0;
    std::uint8_t ramp=0;
    std::uint32_t flags=0,occupation=0,elevatedOccupation=0;
    int owner=-1,elevatedOwner=-1,land=0,elevatedHead=-1;
};
struct UnitAdmissionRegistry {TerrainCellPoint point;int direction=0;};
struct UnitAdmissionObject {
    std::uint8_t flags=5,crushable=0,crusher=0,train=0,building1350=0;
    int state1b8=0,target=-1,destination=-1;
    bool weapon=false,projectile275=false;
};
// Initial records and associations are supplied. Gate records own canonical
// coordinates, primary lists, kind/Next/House/mission/animation values. The
// additional Cell/object records use those same logical identities.
struct UnitAdmissionWorld {
    MovementGateWorld gates;
    std::map<int,UnitAdmissionCell> cells;
    std::map<int,UnitAdmissionObject> objects;
    std::vector<std::optional<UnitAdmissionRegistry>> registry;
    std::array<std::uint32_t,12> speedBits{};
    std::array<TerrainCellPoint,8> directions{};
    // Read-only query and selected output-store observer: kind, subject, a, b.
    std::function<void(char,int,int,int)> trace;
};
// Complete Foot elevation/ramp decision. A null previous Cell requests the
// opposite-neighbor lookup, including when direction is -1. Output bytes are
// retained unless the original writes them. Cells share one fallback identity.
int unitTerrainAdmission(int target,int direction,int& level,std::uint8_t& elevated,
    int previous,UnitAdmissionWorld&);
// Complete Unit admission in the overlay-free, UnitType+B94 restriction -1, loading=1,
// unpromoted/count704=0 profile. Stable stationary Unit and ordinary/gate Building
// residents, no team/passengers/special Building type flags, actual Drive leaves.
// Numeric return codes are deliberately unnamed. Moving/combat/overlay branches
// are outside this entry's supported domain, not fabricated success callbacks.
int ordinaryUnitAdmission(int mover,int target,int direction,int level,int previous,
    std::uint8_t consultLocomotor,UnitAdmissionWorld&);
}
