// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "sim/Facing.hpp"
#include <functional>
#include <string>
namespace ra2 {
struct Position { double x=0,y=0; };
// Coordinates here are temporary cell-space adapter values, not recovered locomotion.
class Simulation {
    Position goal_{};
public:
    Position position{};
    int elevation=0;
    std::int32_t tick=0;
    Facing body,turret;
    bool moving=false,selected=false,paused=false;
    double adapterSpeed=0.08; // cells/tick; explicitly NOT rules Speed=6 conversion
    std::string status="LEFT CLICK THE RHINO TO SELECT";
    Simulation(Position start,int z,int rot);
    bool move(Position target,const std::function<bool(int,int,int)>& clear);
    void turnBody(int delta);
    void turnTurret(int delta);
    void aim(Position target);
    void stop();
    void step();
};
std::uint16_t directionTo(Position from,Position to);
}
