// SPDX-License-Identifier: GPL-3.0-or-later
#include "sim/MovingUnitAdmission.hpp"
#include "sim/OriginalMath.hpp"
#include <algorithm>
#include <stdexcept>
namespace ra2::admission_detail {
namespace {
void event(UnitAdmissionWorld& w,char k,int id=0,int a=0,int b=0){if(w.trace)w.trace(k,id,a,b);}
int bin(std::uint16_t heading){return (((unsigned(heading)>>12)+1)>>1)&7;}
int sub(int a,int b){return signed32(std::uint32_t(a)-std::uint32_t(b));}
}
bool isMoving(const UnitAdmissionMotionActor& a){
    return a.destination!=Coord{}||(a.head!=Coord{}&&
        (a.head.x!=a.position.x||a.head.y!=a.position.y));
}
bool switchPending(const UnitAdmissionMotionActor& a,const DriveData& data){
    if(a.queueHead< -1||a.queueHead>8)return false;
    if(a.track<0||a.track>=64)throw std::invalid_argument("Moving admission requires an ordinary transition record");
    const auto& transition=data.transitions[std::size_t(a.track)];
    const int selected=a.shortTrack?transition.shortTrack:transition.rawTrack;
    if(a.queueHead==8||a.queueHead==-1)return false;
    const int direction=bin(std::uint16_t(std::uint32_t(transition.facing)<<8));
    if(direction==a.queueHead)return false;
    // The stock descriptor zero has a zero jump field, so cannot pass the
    // original nonzero-index check. No extracted descriptor table is embedded.
    if(!selected)return false;
    if(selected<1||selected>6)throw std::invalid_argument("Moving admission special descriptor is not recovered");
    if(data.tracks[std::size_t(selected-1)].jumpIndex!=a.index||a.index==0)return false;
    const auto candidate=data.transitions[std::size_t(a.queueHead+direction*8)].rawTrack;
    if(!candidate)return false;
    if(candidate<1||candidate>6)throw std::invalid_argument("Moving admission special candidate is not recovered");
    return data.tracks[std::size_t(candidate-1)].entryIndex!=0;
}
std::optional<int> movingResident(int mover,int resident,int& result,
    UnitAdmissionWorld& w,const UnitAdmissionMotionWorld& motion){
    const auto& own=motion.actors.at(mover);const auto& other=motion.actors.at(resident);
    const auto& data=*motion.data;OriginalRounding rounding;
    const auto current=[&](int id,const UnitAdmissionMotionActor& a){
        const auto heading=a.body.current(w.gates.tick);event(w,'J',id,heading);return heading;
    };
    const int ownDirection=bin(current(mover,own));
    const int oppositeDirection=bin(std::uint16_t(current(resident,other)+0x7fff));
    const auto bearing=destinationDirection(data.directionsToTargets,own.position,other.position);
    event(w,'B',0,bearing);
    if(ownDirection==oppositeDirection){
        event(w,'Q',resident);event(w,'Q',mover);
        const double x=sub(own.position.x,other.position.x),y=sub(own.position.y,other.position.y),z=sub(own.position.z,other.position.z);
        // Preserve the actual x87 product/add order and signed wrapped deltas.
        const double squared=(x*x+z*z)+y*y;
        const int distance=signed32(std::uint32_t(std::int64_t(motion.squareRoot(squared))));event(w,'Z',0,distance);
        if(distance<=511&&bin(bearing)==ownDirection)return 7;
    }
    if(other.eligibility5a0){
        // Actual Unit kind query occurs only after the live eligibility byte.
        event(w,'K',resident,w.gates.objects.at(resident).kind);
        result=std::max(result,2);
    }else{
        event(w,'Y',resident);
        const bool pending=switchPending(other,data);event(w,'y',resident,pending);
        if(pending)result=std::max(result,2);
    }
    return std::nullopt;
}
}
