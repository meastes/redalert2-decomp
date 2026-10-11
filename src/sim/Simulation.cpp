// SPDX-License-Identifier: GPL-3.0-or-later
#include "sim/Simulation.hpp"
#include <cmath>
#include <numbers>

namespace ra2 {
std::uint16_t directionTo(Position from,Position to) {
    // Host adapter: grid axes point SE/SW, angular zero points screen north.
    const double dx=to.x-from.x,dy=to.y-from.y;
    const auto angle=std::atan2(dx-dy,-dx-dy);
    return std::uint16_t(std::int64_t(std::llround(angle*65536/(2*std::numbers::pi))));
}
Simulation::Simulation(Position start,int z,int rot):position(start),elevation(z) {
    body.setRate(rot);turret.setRate(rot);body.setCurrent(0,0);turret.setCurrent(0,0);
}
bool Simulation::move(Position target,const std::function<bool(int,int,int)>& clear) {
    if(!std::isfinite(target.x)||!std::isfinite(target.y)) return false;
    const double dx=target.x-position.x,dy=target.y-position.y,distance=std::hypot(dx,dy);
    if(distance>1024) return false;
    // Bounded straight-line clearance sampling, no route finding or original collision claim.
    const int steps=std::max(1,int(std::ceil(distance*16)));
    for(int i=0;i<=steps;++i) {
        const double t=double(i)/steps;const double x=position.x+dx*t,y=position.y+dy*t;
        for(const double ox:{-0.25,0.25}) for(const double oy:{-0.25,0.25})
            if(!clear(int(std::floor(x+ox)),int(std::floor(y+oy)),elevation)) {status="ROUTE REJECTED: ONLY LEVEL CLEAR GROUND IS ENABLED";return false;}
    }
    goal_=target;moving=distance>0.01;
    if(moving) {auto dir=directionTo(position,target);body.setDesired(dir,tick);turret.setDesired(dir,tick);}
    status="STRAIGHT MOVE / APPROXIMATE TRANSLATION";return true;
}
void Simulation::turnBody(int delta) {moving=false;body.setDesired(std::uint16_t(body.desired+delta),tick);status="BODY TURN / RECOVERED FACING ARITHMETIC";}
void Simulation::turnTurret(int delta) {turret.setDesired(std::uint16_t(turret.desired+delta),tick);status="TURRET TURN / INDEPENDENT HEADING";}
void Simulation::aim(Position target) {turret.setDesired(directionTo(position,target),tick);status="TURRET AIM / TEMPORARY CONTROL";}
void Simulation::stop() {moving=false;status="STOPPED";}
void Simulation::step() {
    if(paused) return;tick=signed32(std::uint32_t(tick)+1);
    if(!moving||body.rotating(tick)) return;
    const double dx=goal_.x-position.x,dy=goal_.y-position.y,d=std::hypot(dx,dy);
    if(d<=adapterSpeed) {position=goal_;moving=false;status="ARRIVED / APPROXIMATE TRANSLATION";}
    else {position.x+=dx/d*adapterSpeed;position.y+=dy/d*adapterSpeed;}
}
}
