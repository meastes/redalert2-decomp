// SPDX-License-Identifier: GPL-3.0-or-later
#include "sim/Drive.hpp"
#include <algorithm>
#include <cmath>
#include <cfenv>
#include <stdexcept>

#if defined(__clang__)
#pragma STDC FENV_ACCESS ON
#endif

namespace ra2 {
namespace {
// The original FTOL helper loads 0x0e7f and leaves it active: binary64 precision,
// round toward zero. ARM64's per-thread FP environment supplies the same rounding
// for these bounded binary64/float operations; restore the host mode afterward.
class OriginalRounding {
    int previous_=std::fegetround();
public:
    OriginalRounding() { if(std::fesetround(FE_TOWARDZERO)!=0) throw std::runtime_error("Required FP rounding unavailable"); }
    ~OriginalRounding() { std::fesetround(previous_); }
};
constexpr double TrackFraction=0x1.2492492492492p-3; // owned binary64 1/7
constexpr double ArrivalFraction=0x1.745d1745d1746p-4; // owned binary64 1/11
}
int internalSpeed(int value,int previous) {
    // Base RA2 INI conversion block 0x6D2021..0x6D2061.
    if(value==-1) return previous;
    return std::min(255,std::clamp(value,0,100)*256/100);
}
int currentSpeed(int speed,double percentage) {
    // Healthy/unpromoted, country and instance multipliers == 1. Original FTOL
    // truncates after multiplying the integer base speed by the clamped percentage.
    if(!std::isfinite(percentage)) throw std::invalid_argument("Non-finite drive percentage");
    OriginalRounding rounding;
    return int(speed*std::clamp(percentage,0.0,1.0));
}
Coord cellCenter(int x,int y,int z) { return {x*256+128,y*256+128,z}; }
std::pair<int,int> directionOffset(int d) {
    if(d<0||d>7) throw std::invalid_argument("Drive direction outside 0..7");
    constexpr std::array<std::pair<int,int>,8> offsets{{{0,-1},{1,-1},{1,0},{1,1},{0,1},{-1,1},{-1,0},{-1,-1}}};
    return offsets[std::size_t(d)];
}
Drive::Drive(std::shared_ptr<const DriveData> data,Coord start,int rot,int speed)
    :data_(std::move(data)),position(start),baseSpeed(internalSpeed(speed)) {
    if(!data_||data_->tracks[0].points.empty()||data_->tracks[1].points.empty())
        throw std::invalid_argument("Original drive data is required");
    body.setRate(rot);turret.setRate(rot);
}
void Drive::order(Coord target,const std::vector<int>& directions) {
    for(int d:directions) (void)directionOffset(d);
    destination=target;hasDestination=!directions.empty()||driving;
    route.assign(directions.begin(),directions.end());manualTurret=false;
}
void Drive::stop() {
    // Original ILocomotion::Stop_Moving caps speed and clears destination; the
    // command adapter clears its supplied route. An active cell track finishes.
    movementScale=std::min(movementScale,data_->stopScale);
    hasDestination=false;route.clear();
}
void Drive::prepare(std::int32_t tick) {
    if(!hasDestination||route.empty()) return;
    const int d=route.front();const auto wanted=std::uint16_t(d<<13);
    if(body.current(tick)!=wanted) {body.setDesired(wanted,tick);return;}
    const auto [dx,dy]=directionOffset(d);
    head={position.x+dx*256,position.y+dy*256,position.z};
    movementScale=terrainScale;track=d;index=0;driving=true;route.pop_front();
}
void Drive::advance(std::int32_t tick,bool suppressSpeed) {
    if(!driving||track<0) {accumulator=0;return;}
    if(!suppressSpeed) accumulator+=currentSpeed(baseSpeed,movementScale);
    const auto transform=data_->directions.at(std::size_t(track));
    const auto& points=data_->tracks.at(std::size_t(transform.rawTrack-1)).points;
    auto point=[&](int i) {
        auto p=points.at(std::size_t(i));
        if(transform.flags&1) {std::swap(p.x,p.y);p.facing=(-64-p.facing)&255;}
        if(transform.flags&2) {p.x=-p.x;p.facing=(-p.facing)&255;}
        if(transform.flags&4) {p.y=-p.y;p.facing=(-128-p.facing)&255;}
        p.x+=head.x;p.y+=head.y;return p;
    };
    // Strictly > 7, not >= 7. Residual seven remains an interpolation update.
    while(accumulator>7) {
        accumulator-=7;
        const auto& raw=points.at(std::size_t(index));
        if(index!=0 && raw.x==0 && raw.y==0) {
            const int distance=std::abs(head.x-position.x)+std::abs(head.y-position.y);
            // Original x87 order and its 1/11 binary64 constant. On the bounded
            // straight tracks this truncation is checked against original code.
            accumulator+=int((1.0-distance*ArrivalFraction)*7.0);
            position=head;head={};track=-1;index=0;driving=false;return;
        }
        const auto p=point(index);
        position={p.x,p.y,head.z};body.setCurrent(std::uint16_t(p.facing<<8),tick);
        ++index;
    }
    if(accumulator>0) {
        const auto& raw=points.at(std::size_t(index));
        if(index!=0 && raw.x==0 && raw.y==0) return;
        const auto p=point(index);
        // Original stores a single-precision fraction, then FTOLs each component.
        // Do not replace this with normalization, a fixed speed, or an endpoint lerp.
        const float fraction=float(accumulator*TrackFraction);
        const Coord candidate{position.x+int((p.x-position.x)*double(fraction)),
                              position.y+int((p.y-position.y)*double(fraction)),position.z};
        auto cell=[](Coord c){return std::pair{c.x/256,c.y/256};};
        const Coord next{p.x,p.y,head.z};
        // The original prevents a diagonal interpolant from briefly entering a
        // third cell at a corner. It holds at residual <=3, otherwise takes next.
        if(cell(candidate)!=cell(position) && cell(candidate)!=cell(next)) {
            if(accumulator>3) position=next;
        } else position=candidate;
    }
}
void Drive::updateTurret(std::int32_t tick) {
    // No combat target, no spinning/locked weapon, no destination actor object.
    // Full original routine: 0x6F03D0. A busy turret finishes its current request.
    if(!manualTurret && !turret.rotating(tick)) turret.setDesired(body.current(tick),tick);
    turretTurning=turret.rotating(tick);
}
void Drive::process(std::int32_t tick) {
    OriginalRounding rounding;
    if(driving && track>=0) {
        advance(tick,false);
        if(!driving && (hasDestination || !route.empty())) {prepare(tick);advance(tick,true);}
    } else if(body.rotating(tick)) {
        wasRotating=true;
    } else {
        wasRotating=false;
        if(hasDestination || !route.empty()) {prepare(tick);advance(tick,false);}
    }
    if(!driving && route.empty()) hasDestination=false;
    updateTurret(tick);
}
}
