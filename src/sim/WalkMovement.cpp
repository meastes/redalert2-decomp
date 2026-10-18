// SPDX-License-Identifier: GPL-3.0-or-later
#include "sim/WalkMovement.hpp"
#include "sim/GroundMovementPlacement.hpp"
#include "sim/OriginalMath.hpp"
#include <cmath>
#include <limits>
#include <stdexcept>

namespace ra2 {
std::uint8_t processCommittedWalk(WalkMovementState& w,WalkMovementActor a,
    const WalkMovementNumerics& n,const WalkMovementServices& s,int tick,
    int bridgeHeight,Coord empty) {
    const auto event=[&](char c,std::int64_t x=0,std::int64_t y=0,std::int64_t z=0){if(s.trace)s.trace(c,x,y,z);};
    const auto actorStore=[&](int offset,int value){event('A',offset,std::uint32_t(value));};
    const auto byte=[&](std::uint8_t& target,int offset,std::uint8_t value,char owner){target=value;event(owner,offset,value);};
    const auto coordinates=[&]{event('C');return a.ground.position;};
    const auto cell=[](Coord p){return TerrainCellPoint{std::int16_t(p.x/256),std::int16_t(p.y/256)};};
    const auto integer=[](double value){
        if(!std::isfinite(value)||value<-2147483648.0||value>=2147483648.0)
            throw std::invalid_argument("Walk numeric result outside recovered finite domain");
        return std::int32_t(value);
    };
    byte(w.inProcessing35,0x35,1,'L');
    if(w.head==empty)throw std::invalid_argument("Walk needs original head/subcell selection");
    OriginalRounding rounding;
    byte(w.reallyMoving36,0x36,1,'L');
    const auto from=coordinates();
    const auto dx=signed32(std::uint32_t(from.x)-std::uint32_t(w.head.x));
    const auto dy=signed32(std::uint32_t(from.y)-std::uint32_t(w.head.y));
    if(std::abs(std::int64_t(dx))>(1<<20)||std::abs(std::int64_t(dy))>(1<<20)||!n.squareRoot)
        throw std::invalid_argument("Walk distance outside recovered domain/services");
    if(integer(n.squareRoot(double(dx)*dx+double(dy)*dy))<17)
        throw std::invalid_argument("Walk arrival/next-subcell handling requires recovery");
    if(a.immobilized3fc>0)byte(w.reallyMoving36,0x36,0,'L');
    else {
        event('V',1);a.percentage468=1;actorStore(0x468,0);actorStore(0x46c,0x3ff00000);
        if(!s.speed)throw std::invalid_argument("Walk speed service required");
        event('S');const auto speed=s.speed();
        byte(a.field5a1,0x5a1,0,'A');
        const auto point=coordinates();
        const auto heading=destinationDirection(n.direction,point,w.head);
        event('T',heading);a.body.setCurrent(heading,tick);
        // Actor Cell getter precedes the raw actor-position reread.
        event('Q');const auto before=cell(a.ground.position);
        const auto raw=a.ground.position;
        if(!std::isfinite(n.radiansPerFacing)||!n.sine||!n.cosine)
            throw std::invalid_argument("Walk trigonometric services required");
        const double radians=(signed16(heading)-0x3fff)*n.radiansPerFacing;
        const auto y=integer(double(raw.y)-double(n.sine(radians))*speed);
        const auto x=integer(double(n.cosine(radians))*speed+double(raw.x));
        const Coord next{x,y,raw.z};const auto after=cell(next);
        if(before!=after) {
            if(!s.placement.mark)throw std::invalid_argument("Walk crossing requires Mark");
            s.placement.mark(0);
            setFootLocation(a.ground,next,s.placement,actorStore);
            if(!s.lookup)throw std::invalid_argument("Walk crossing requires map lookup");
            auto& oldCell=s.lookup(before);auto& newCell=s.lookup(after);
            if(int(newCell.level)==int(oldCell.level)-4&&(newCell.flags&0x100u))
                byte(a.ground.bridge79,0x79,1,'A');
            if(!(newCell.flags&0x100u)&&(oldCell.flags&0x100u))
                byte(a.ground.bridge79,0x79,0,'A');
            setActorRelativeHeight(a.ground,0,bridgeHeight,s.placement,actorStore);
            s.placement.mark(1);
            if(!s.currentCell)throw std::invalid_argument("Walk crossing requires current Cell");
            auto& current=s.currentCell(a.ground.position);
            if(!s.dirty)throw std::invalid_argument("Walk crossing requires dirty Cell effect");
            s.dirty(current);
        } else {
            const auto saved=a.ground.marked74;byte(a.ground.marked74,0x74,0,'A');
            setFootLocation(a.ground,next,s.placement,actorStore);
            setActorRelativeHeight(a.ground,0,bridgeHeight,s.placement,actorStore);
            byte(a.ground.marked74,0x74,saved,'A');
        }
    }
    byte(a.field57a,0x57a,0,'A');byte(w.inProcessing35,0x35,0,'L');
    return w.moving34; // Original returns the raw Is_Moving byte, not really36.
}
}
