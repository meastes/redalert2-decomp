// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "sim/ActorGroundState.hpp"
#include "sim/TerrainOccupation.hpp"
#include <functional>

namespace ra2 {
// Walk has its own destination/head and three raw bytes. It is not a Drive.
struct WalkMovementState {
    Coord destination,head;
    std::uint8_t moving34=0,inProcessing35=0,reallyMoving36=0;
};
// Borrow the same Foot/Object fields used by placement, never mirror a Drive.
struct WalkMovementActor {
    ActorGroundState& ground;
    Facing& body;
    std::int32_t& immobilized3fc;
    double& percentage468;
    std::uint8_t& field5a1;
    std::uint8_t& field57a;
};
struct WalkMovementCell {std::int8_t level=0;std::uint32_t flags=0;};
struct WalkMovementNumerics {
    const DirectionData& direction;
    double radiansPerFacing=0;
    std::function<double(double)> squareRoot;
    std::function<float(double)> sine,cosine;
};
struct WalkMovementServices {
    std::function<std::int32_t()> speed;
    ActorGroundServices placement; // named Mark and map-floor effects
    std::function<WalkMovementCell&(TerrainCellPoint)> lookup;
    std::function<WalkMovementCell&(Coord)> currentCell;
    std::function<void(WalkMovementCell&)> dirty;
    // Read-only diagnostic observer; A/L stores and named C/V/S/T/Q/D queries.
    std::function<void(char,std::int64_t,std::int64_t,std::int64_t)> trace;
};
// Complete Walk Process71DFF0 -> Movement_AI71E220 paths with a nonempty head
// at planar distance >=17. Arrival, selecting the next subcell and initial
// routing remain explicit refusals; this is not yet runtime infantry walking.
// Named speed/Mark/floor/map/dirty effects and initial associations are supplied.
std::uint8_t processCommittedWalk(WalkMovementState&,WalkMovementActor,
    const WalkMovementNumerics&,const WalkMovementServices&,std::int32_t tick,
    std::int32_t bridgeHeight,Coord empty={});
}
