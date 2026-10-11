// SPDX-License-Identifier: GPL-3.0-or-later
#include "sim/Simulation.hpp"
#include <cmath>
#include <numbers>
#include <stdexcept>

namespace ra2 {
std::uint16_t directionTo(Position from,Position to) {
    // Host adapter for mouse/manual aim. Original grid direction 0 is decreasing Y.
    const auto angle=std::atan2(to.x-from.x,from.y-to.y);
    return std::uint16_t(std::int64_t(std::llround(angle*65536/(2*std::numbers::pi))));
}
static Coord startingCoordinate(Position p) {
    if(!std::isfinite(p.x)||!std::isfinite(p.y)||p.x<0||p.y<0||p.x>1024||p.y>1024)
        throw std::invalid_argument("Invalid simulation start");
    // Bounded flat-plane Z=0; terrain elevation remains separate presentation data.
    return {int(std::llround(p.x*256)),int(std::llround(p.y*256)),0};
}
Simulation::Simulation(Position start,int z,int rot,int speed,std::shared_ptr<const DriveData> data)
    :drive(std::move(data),startingCoordinate(start),rot,speed),elevation(z) {refresh();}
void Simulation::refresh() {position={drive.position.x/256.0,drive.position.y/256.0};moving=drive.active();}
bool Simulation::move(Position target,const std::function<bool(int,int,int)>& clear) {
    if(!std::isfinite(target.x)||!std::isfinite(target.y)) return false;
    const Coord anchor=drive.driving?drive.head:drive.position;
    const Position from{anchor.x/256.0,anchor.y/256.0};
    const double dx=target.x-from.x,dy=target.y-from.y;
    if(std::hypot(dx,dy)>32) {status="BOUNDED TEST: CHOOSE A DESTINATION WITHIN 23 CELLS";return false;}
    const int direction=((unsigned(directionTo(from,target))+4096)>>13)&7;
    const auto [ox,oy]=directionOffset(direction);
    const int count=int(std::llround((dx*ox+dy*oy)/(ox*ox+oy*oy)));
    if(count<1||count>23) {status="CHOOSE A DESTINATION 1-23 CELLS AWAY";return false;}
    // Temporary eight-way command adapter. A ray is checked conservatively; this
    // does not perform or claim original pathfinding, footprint or terrain rules.
    const int samples=count*32;
    for(int i=0;i<=samples;++i) {
        const double distance=double(i)*count/samples;
        const double x=from.x+ox*distance,y=from.y+oy*distance;
        for(const double px:{-0.25,0.25}) for(const double py:{-0.25,0.25})
            if(!clear(int(std::floor(x+px)),int(std::floor(y+py)),elevation)) {
                status="ROUTE REJECTED: CHOOSE A LEVEL CLEAR EIGHT-WAY RAY";return false;
            }
    }
    // Redirects during translation are queued until the active cell completes.
    // Curved tracks are deliberately outside this milestone and remain an adapter.
    drive.order({anchor.x+ox*count*256,anchor.y+oy*count*256,0},std::vector<int>(count,direction));
    drive.navigationTarget=drive.destination;
    pendingBodyTurn_.reset();stopRequested_=false;refresh();
    status="RECOVERED STRAIGHT TRACK / EIGHT-WAY COMMAND ADAPTER";return true;
}
void Simulation::turnBody(int delta) {
    const auto heading=std::uint16_t(drive.body.desired+delta);drive.stop();drive.navigationTarget.reset();stopRequested_=true;
    if(drive.driving) pendingBodyTurn_=heading;
    else drive.body.setDesired(heading,tick);
    refresh();status="BODY TURN / ACTIVE CELL FINISHES BEFORE MANUAL TURN";
}
void Simulation::turnTurret(int delta) {
    drive.manualTurret=true;drive.turret.setDesired(std::uint16_t(drive.turret.desired+delta),tick);
    status="MANUAL TURRET OVERRIDE / NEXT MOVE RESTORES FOLLOWING";
}
void Simulation::aim(Position target) {
    if(!std::isfinite(target.x)||!std::isfinite(target.y)) return;
    if(target.x<0||target.y<0||target.x>1024||target.y>1024) {status="AIM WITHIN THE MAP COORDINATE BOUNDS";return;}
    drive.aimAt(startingCoordinate(target),tick);
    status="RECOVERED BEARING / MANUAL AIM CONTROL";
}
void Simulation::stop() {drive.stop();drive.navigationTarget.reset();stopRequested_=true;pendingBodyTurn_.reset();refresh();status=drive.driving?"STOP REQUESTED / FINISHING ACTIVE CELL":"STOPPED";}
void Simulation::step() {
    if(paused) return;tick=signed32(std::uint32_t(tick)+1);
    const bool wasMoving=moving;drive.processMovement(tick);
    // The prototype owns this coordinate target, not a full mission/actor object.
    // Clear it on arrival before the original turret update sees a zero vector.
    if(!drive.active()) drive.navigationTarget.reset();
    drive.updateTurret(tick);
    if(!drive.driving && pendingBodyTurn_) {drive.body.setDesired(*pendingBodyTurn_,tick);pendingBodyTurn_.reset();}
    refresh();if(wasMoving&&!moving) status=stopRequested_?"STOPPED / ACTIVE CELL FINISHED":"ARRIVED / ORIGINAL STRAIGHT-TRACK MOVEMENT";
}
}
