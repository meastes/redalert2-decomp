// SPDX-License-Identifier: GPL-3.0-or-later
#include "sim/GroundDriveProcess.hpp"
#include "sim/OriginalMath.hpp"
#include <bit>
#include <cmath>
#include <stdexcept>
namespace ra2 {
namespace {
int add(int a,int b){return signed32(std::uint32_t(a)+std::uint32_t(b));}
std::int16_t cell(int n){return std::bit_cast<std::int16_t>(std::uint16_t(n/256));}
void write(const GroundStateStore& w,int off,int value){if(w)w(off,value);}
bool moving(const GroundDriveProcessState& s){
    const auto& m=s.movement;
    return s.destination!=Coord{}||(m.head!=Coord{}&&
        (m.head.x!=m.actor.position.x||m.head.y!=m.actor.position.y));
}
void consume(GroundDriveProcessState& s,int count){
    for(int i=0;i<24-count;++i)s.route[std::size_t(i)]=s.route[std::size_t(i+count)];
    // Original copies 22/23 slots and writes only the final slot to -1.
    // With a sentinel-terminated queue both retained tail slots are already -1.
    s.route.back()=-1;
}
void prepare(GroundDriveProcessState& s,const DriveData& data,int tick,int padding,
    const GroundDriveProcessServices& svc,const GroundStateStore& w,
    const std::function<bool(std::int16_t,std::int16_t)>& gate){
    auto& m=s.movement;
    if(s.route[0]==-1&&!moving(s)){m.head={};m.driving=false;return;}
    if(s.destination==Coord{})return;
    if(s.route[0]==-1){
        s.retryStart=tick;s.retryPadding=padding;s.retryRemaining=0;
        svc.noRoute();return;
    }
    const int first=s.route[0];const auto [dx,dy]=directionOffset(first);
    const Coord next{add(m.actor.position.x,dx*256),add(m.actor.position.y,dy*256),m.actor.position.z};
    const int currentLevel=svc.cell(m.actor.position).level;
    (void)svc.cell(next);
    if(gate){if(!gate(cell(next.x),cell(next.y)))return;}
    else svc.reserve(cell(next.x),cell(next.y));
    const auto wanted=std::uint16_t(std::uint32_t(first)<<13);
    if(m.body.current(tick)!=wanted){m.body.setDesired(wanted,tick);return;}
    const auto target=svc.wordCell(cell(next.x),cell(next.y));
    svc.advance.ground.mark(0);svc.admit(target,first,currentLevel);svc.advance.ground.mark(1);
    const int delta=currentLevel-svc.wordCell(cell(next.x),cell(next.y)).level;
    int land=1,admissionLevel=currentLevel;
    if(std::abs(delta)<2){
        admissionLevel=svc.wordCell(cell(next.x),cell(next.y)).level;
        land=svc.wordCell(cell(next.x),cell(next.y)).land;
    }
    if(land<0||land>=12)throw std::invalid_argument("Ground Process land outside domain");
    double percentage=svc.trackSpeed[std::size_t(land)];
    if(percentage>1.)percentage=1.;
    const Coord center=svc.center(svc.wordCell(cell(next.x),cell(next.y)));
    const int nextFloor=svc.advance.ground.floor(center);
    const int oldFloor=svc.advance.ground.floor(m.actor.position);
    if(nextFloor>oldFloor)percentage*=svc.uphill;
    else if(nextFloor<oldFloor)percentage*=svc.downhill;
    if(percentage==0.)percentage=.5;
    s.percentage=percentage;
    svc.markNext(cell(next.x),cell(next.y));
    int second=s.route[1];
    if(second==-1){
        const auto difference=[](int a,int b){return signed32(std::uint32_t(a)-std::uint32_t(b));};
        const double x=difference(m.actor.position.x,s.destination.x),y=difference(m.actor.position.y,s.destination.y),
            z=difference(m.actor.position.z,s.destination.z);
        const double distance=svc.squareRoot((z*z+y*y)+x*x);
        if(!std::isfinite(distance)||distance<0||distance>2147483647.)
            throw std::invalid_argument("Ground Process distance outside finite int32 profile");
        if(int(distance)>512)svc.noRoute();
        second=first;
    }
    const auto [nx,ny]=directionOffset(second);
    const auto liveTarget=svc.liveCell(target.identity);
    // Actual neighbor helper calls the word lookup with wrapped word addition.
    (void)svc.wordCell(std::bit_cast<std::int16_t>(std::uint16_t(int(liveTarget.x)+nx)),
        std::bit_cast<std::int16_t>(std::uint16_t(int(liveTarget.y)+ny)));
    int track=first*8+second;
    if(!data.transitions[std::size_t(track)].rawTrack)track=first*9;
    Coord head=next;const int count=(data.transitions[std::size_t(track)].flags&8)?2:1;
    if(count==2){
        (void)svc.wordCell(cell(next.x),cell(next.y));
        head.x=add(head.x,nx*256);head.y=add(head.y,ny*256);
        const auto secondCell=svc.wordCell(cell(head.x),cell(head.y));svc.admit(secondCell,second,admissionLevel);
        s.crossing57b=1;
    }
    consume(s,count);s.nextX=cell(head.x);s.nextY=cell(head.y);
    write(w,0x450,signed32(std::uint16_t(s.nextX)|(std::uint32_t(std::uint16_t(s.nextY))<<16)));
    m.index=0;m.head=head;m.driving=true;m.track=track;
    (void)svc.cell(head);
    const auto& raw=data.tracks.at(std::size_t(data.transitions[std::size_t(track)].rawTrack-1));
    if(raw.cellIndex>m.index){
        auto p=raw.points.at(std::size_t(raw.cellIndex));const auto& t=data.transitions[std::size_t(track)];
        if(t.flags&1)std::swap(p.x,p.y);
        if(t.flags&2)p.x=signed32(0u-std::uint32_t(p.x));
        if(t.flags&4)p.y=signed32(0u-std::uint32_t(p.y));
        svc.markOccupation({add(head.x,p.x),add(head.y,p.y),m.actor.position.z});
    }
    svc.markOccupation(head);
}
bool process(GroundDriveProcessState& s,const DriveData& data,int speed,
    int tick,int padding,const GroundDriveProcessServices& svc,
    const GroundStateStore& w,const GroundStateStore& rw,
    const std::function<bool(std::int16_t,std::int16_t)>& gate){
    if(!svc.cell||!svc.wordCell||!svc.liveCell||(!gate&&!svc.reserve)||!svc.markNext||!svc.center||!svc.admit||!svc.noRoute||!svc.markOccupation||!svc.squareRoot||
       !svc.advance.ground.floor||!svc.advance.ground.mark||!svc.advance.coordinateCell||!svc.advance.wordCell||
       !svc.advance.unmarkOccupation||!svc.advance.notify||!svc.advance.postCell||
       s.movement.actor.bridge79||s.route.back()!=-1||speed<0||speed>255)
        throw std::invalid_argument("Ground Process services/state outside domain");
    if(!std::isfinite(s.percentage)||!std::isfinite(s.instancePercentage))
        throw std::invalid_argument("Ground Process nonfinite percentage");
    bool end=false;for(int d:s.route){if(d==-1)end=true;else if(end||d<0||d>7)throw std::invalid_argument("Ground Process route outside domain");}
    for(float n:svc.trackSpeed)if(!std::isfinite(n))throw std::invalid_argument("Ground Process nonfinite speed");
    if(!std::isfinite(svc.uphill)||!std::isfinite(svc.downhill))throw std::invalid_argument("Ground Process nonfinite slope factor");
    OriginalRounding rounding;
    observeDriveRamp(s.ramps,[&]{(void)svc.cell(s.movement.actor.position);return svc.cell(s.movement.actor.position).ramp;},tick,padding,rw);
    auto& m=s.movement;
    auto advanceServices=svc.advance;
    advanceServices.rejectedSwitchAdmission=[&](Coord target,int direction){
        (void)svc.cell(m.actor.position);const int level=svc.cell(m.actor.position).level;
        const auto c=svc.wordCell(cell(target.x),cell(target.y));svc.admit(c,direction,level);
    };
    const auto advance=[&](bool suppress){
        if(m.driving&&m.track!=-1)s.instancePercentage=std::clamp(s.percentage,0.,1.);
        advanceOrdinaryGroundDrive(m,data,speed,s.percentage,tick,suppress,advanceServices,w,s.route[0]);
    };
    if(m.track!=-1&&m.driving){
        advance(false);
        if(m.track==-1&&(moving(s)||s.route[0]!=-1)){prepare(s,data,tick,padding,svc,w,gate);advance(true);}
    }else if(m.body.rotating(tick)){s.wasRotating=true;}
    else{
        if(s.wasRotating){s.wasRotating=false;svc.advance.notify(0);}
        if(moving(s)||s.route[0]!=-1){prepare(s,data,tick,padding,svc,w,gate);advance(false);}
    }
    if((m.body.rotating(tick)||(moving(s)&&m.head!=Coord{}&&currentSpeed(speed,s.instancePercentage)>0))&&tick%10==0){
        (void)svc.cell(m.actor.position);(void)svc.cell(m.actor.position);
    }
    if(s.destination==Coord{}&&m.head==Coord{}&&s.route[0]==-1&&s.instancePercentage>0.)s.instancePercentage=0.;
    return moving(s);
}
}
bool processOrdinaryGroundDrive(GroundDriveProcessState& s,const DriveData& data,int speed,
    int tick,int padding,const GroundDriveProcessServices& svc,
    const GroundStateStore& w,const GroundStateStore& rw){
    return process(s,data,speed,tick,padding,svc,w,rw,{});
}
bool processGatedOrdinaryGroundDrive(GroundDriveProcessState& s,const DriveData& data,int speed,
    int tick,int padding,const GroundDriveProcessServices& svc,
    const std::function<bool(std::int16_t,std::int16_t)>& gate,
    const GroundStateStore& w,const GroundStateStore& rw){
    if(!gate)throw std::invalid_argument("Ground Process requires a result-bearing gate check");
    return process(s,data,speed,tick,padding,svc,w,rw,gate);
}
}
