// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "sim/Drive.hpp"
#include <functional>
#include <optional>
#include <string>
namespace ra2 {
struct Position { double x=0,y=0; };
// Command/presentation adapter around the recovered, integer-coordinate drive core.
class Simulation {
    std::optional<std::uint16_t> pendingBodyTurn_;
    bool stopRequested_=false;
    void refresh();
public:
    Drive drive;
    Position position{}; // Read-only-by-convention presentation snapshot, in cells.
    int elevation=0;
    std::int32_t tick=0;
    bool moving=false,selected=false,paused=false;
    std::string status="LEFT CLICK THE RHINO TO SELECT";
    Simulation(Position start,int z,int rot,int speed,std::shared_ptr<const DriveData> data,bool passive=false);
    bool move(Position target,const std::function<bool(int,int,int)>& clear,bool append=false);
    void turnBody(int delta);
    void turnTurret(int delta);
    void aim(Position target);
    void stop();
    void step();
};
std::uint16_t directionTo(Position from,Position to);
}
