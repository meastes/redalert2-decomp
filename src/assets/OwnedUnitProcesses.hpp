// SPDX-License-Identifier: GPL-3.0-or-later
// Borrow two exact membership-bound Process records and their shared map/type.
// The enclosing stable owner keeps records, services, map and Drive data alive.
// Initial type/House/timer records and named services are explicit supplied inputs.
// This binding does not construct actors, schedule ticks or enable runtime Unit1.
#pragma once
#include "assets/PreparedUnitMembership.hpp"
#include <array>
#include "sim/MovingUnitAdmission.hpp"
#include "sim/UnitNextCell.hpp"
#include <stdexcept>
#include <bit>
#include <utility>
namespace ra2 {
// Opaque retry/wait padding is supplied at its separate child boundaries.
struct OwnedUnitProcessActorInputs {
    GroundDriveResidentRetry retry;
    int waitPadding=0;
};
// Opt-in only after the enclosing world's membership/preview/drawing evidence.
// The default retains the existing live Advance6/7 refusals.
enum class OwnedUnitAdvancePolicy { guarded, ordinaryAdmission };
struct OwnedUnitProcessesInputs {
    std::uint8_t flags=0,crusher=0;
    int houseIndex=0;
    std::uint32_t houseAllies=0;
    int waitDuration=0;
    std::array<OwnedUnitProcessActorInputs,2> actors;
    OwnedUnitAdvancePolicy advancePolicy=OwnedUnitAdvancePolicy::guarded;
};
// Immovable: shared query callbacks capture this binding. Clone logical records
// into fresh owners, construct/rebind here, then copy the two wait records.
class OwnedUnitProcesses {
    OwnedUnitProcessesInputs inputs_;
    PreparedUnitMembership& member_;
    std::array<GroundDriveProcessState*,2> actors_;
    std::array<GroundDriveProcessServices,2> services_;
    PreparedMembershipMap map_;
    const DriveData& data_;
    UnitAdmissionWorld world_;
    PreparedUnitMembership::Query query_;
    GroundDriveProcessState& state(int id){return *actors_.at(std::size_t(id));}
    void refresh(int tick){
        auto& member=member_;
        if(member.membership.actors.size()!=2||!member.membership.actors.contains(0)||
           !member.membership.actors.contains(1)||member.houses.loading!=1)
            throw std::invalid_argument("Owned Process requires two loaded Unit bindings");
        world_.gates.tick=tick;
        for(int id:{0,1}){
            const auto& a=member.membership.actors.at(id);
            const auto& d=member.actorDiscovery(id);
            const auto& movement=member.actorState(id).movement;
            if(d.owner!=inputs_.houseIndex||d.hasTag||a.alternate||movement.actor.bridge79||
               (a.next!=-1&&!member.membership.actors.contains(a.next)))
                throw std::invalid_argument("Owned Process requires nonbridge House0 Units");
            auto& gate=world_.gates.objects[id];gate.owner=inputs_.houseIndex;gate.mission=d;gate.next=a.next;
            world_.objects[id].flags=inputs_.flags;world_.objects[id].crusher=inputs_.crusher;
        }
        for(std::size_t i=0;i<=map_.cells.size();++i){
            const auto& c=i==map_.cells.size()?map_.fallback:*map_.cells[i];
            const auto& m=member.cellMembership(i);
            const auto valid=[&](int id){return id==-1||member.membership.actors.contains(id);};
            if(!valid(m.head)||!valid(m.alternateHead))
                throw std::invalid_argument("Owned Process Cell has an unbound resident");
            auto& gate=world_.gates.cells[int(i)];gate.point={c.input.position.x,c.input.position.y};gate.head=m.head;
            auto& a=world_.cells[int(i)];a.level=c.input.level;a.ramp=c.input.slope;a.flags=c.input.flags;
            a.land=c.input.land;a.elevatedHead=m.alternateHead;
            a.occupation=member.occupation[i].ground;a.elevatedOccupation=member.occupation[i].elevated;
        }
    }
    int identity(const GroundDriveCell& c){
        const auto* p=static_cast<const MapCellInput*>(c.identity);
        if(p==&map_.fallback.input)return int(map_.cells.size());
        if(!p)throw std::invalid_argument("Null owned Process Cell");
        const int slot=int(p->position.y)*512+int(p->position.x);
        if(slot<0||slot>=262144)throw std::invalid_argument("Owned Process Cell outside slots");
        const int id=map_.slots[std::size_t(slot)];
        if(id<0||std::size_t(id)>=map_.cells.size()||&map_.cells[std::size_t(id)]->input!=p)
            throw std::invalid_argument("Noncanonical owned Process Cell");
        return id;
    }
public:
    OwnedUnitProcesses(const OwnedUnitProcesses&)=delete;
    OwnedUnitProcesses& operator=(const OwnedUnitProcesses&)=delete;
    OwnedUnitProcesses(OwnedUnitProcesses&&)=delete;
    OwnedUnitProcesses& operator=(OwnedUnitProcesses&&)=delete;
    // Persistent per-actor state. Initial values and clone copies are supplied.
    std::array<GroundDriveMovingWaitState,2> wait;
    OwnedUnitProcesses(PreparedMembershipMap map,PreparedUnitMembership& member,
        std::array<GroundDriveProcessState*,2> actors,std::array<GroundDriveProcessServices,2> services,
        const DriveData& data,OwnedUnitProcessesInputs inputs,PreparedUnitMembership::Query query)
        :inputs_(inputs),member_(member),actors_(actors),services_(std::move(services)),map_(map),data_(data),query_(std::move(query)){
        if(inputs_.flags!=5||inputs_.crusher!=1||inputs_.houseIndex!=0||inputs_.houseAllies!=0)
            throw std::invalid_argument("Owned Process supplied profile outside bounded type/House domain");
        if(inputs_.advancePolicy!=OwnedUnitAdvancePolicy::guarded&&
           inputs_.advancePolicy!=OwnedUnitAdvancePolicy::ordinaryAdmission)
            throw std::invalid_argument("Unknown owned Advance admission policy");
        // Check associations before installing callbacks, without any map/floor query.
        const auto shared=member_.world();
        if(member_.membership.actors.size()!=2||!member_.membership.actors.contains(0)||
           !member_.membership.actors.contains(1)||map_.slots.size()!=262144||
           map_.cells.size()+1!=member_.occupation.size()||!shared.fallbackStore||
           shared.cells.size()!=map_.slots.size()||
           shared.cells.data()!=map_.resident.world.cells.data()||shared.fallback!=&map_.fallback.input)
            throw std::invalid_argument("Owned Processes require canonical shared membership Cells");
        for(std::size_t slot=0;slot<map_.slots.size();++slot){
            const int id=map_.slots[slot];
            if(id<0){
                if(shared.cells[slot])throw std::invalid_argument("Owned Process missing Cell index");
            }else if(std::size_t(id)>=map_.cells.size()||!map_.cells[std::size_t(id)]||
                     shared.cells[slot]!=&map_.cells[std::size_t(id)]->input)
                throw std::invalid_argument("Owned Process map/member identity differs");
        }
        for(int id:{0,1}){
            if(!actors_[id]||&member_.actorState(id)!=actors_[id])
                throw std::invalid_argument("Owned Process requires exact distinct member actor records");
            for(unsigned i=0;i<12;++i)
                if(std::bit_cast<std::uint32_t>(services_[id].trackSpeed[i])!=
                   std::bit_cast<std::uint32_t>(services_[0].trackSpeed[i]))
                    throw std::invalid_argument("Owned Process shared type speeds differ");
        }
        world_.gates.slots=map_.slots;world_.gates.fallbackCell=int(map_.cells.size());
        world_.gates.houses[inputs_.houseIndex]={inputs_.houseIndex,inputs_.houseAllies};
        world_.directions={TerrainCellPoint{0,-1},{1,-1},{1,0},{1,1},{0,1},{-1,1},{-1,0},{-1,-1}};
        for(unsigned i=0;i<12;++i)world_.speedBits[i]=std::bit_cast<std::uint32_t>(services_[0].trackSpeed[i]);
        world_.gates.fallbackStore=[this](TerrainCellPoint p){member_.world().fallbackStore({p.x,p.y});};
        world_.trace=[this](char k,int a,int b,int){
            if(k=='L'&&query_)query_('W',{a,b,0});
            if(k=='F')member_.world().fallbackStore({std::int16_t(a),std::int16_t(b)});
        };
    }
    bool process(int id,int speed,int tick,int timerPadding,
        const GroundStateStore& actorStore,const GroundStateStore& rampStore,
        const GroundStateStore& driveStore,const std::function<void(int)>& failedRoute,
        const std::function<void(char,int)>& decision={}){
        if(id!=0&&id!=1)throw std::invalid_argument("Unknown owned Process actor");
        if(!failedRoute)throw std::invalid_argument("Owned Process requires a named failed-route service");
        // These callbacks are local to this synchronous Process call.
        auto services=services_.at(std::size_t(id));
        services.admit={};services.reserve={};services.advance.driveStore=driveStore;
        services.markNext=[this,id,tick](auto x,auto y){
            refresh(tick);const auto& m=state(id).movement;
            ordinaryUnitNextCell(id,{m.actor.position,m.actor.bridge79},{x,y},1,world_);
        };
        GroundDriveAdmissionServices admission;admission.driveStore=driveStore;
        admission.check=[this,id,tick,&services,&decision](const auto& c,int direction,int level){
            refresh(tick);UnitAdmissionMotionWorld motion;motion.data=&data_;motion.squareRoot=services.squareRoot;
            for(int other:{0,1}){
                const auto& s=state(other);const auto& m=s.movement;auto& a=motion.actors[other];
                a.position=m.actor.position;a.destination=s.destination;a.head=m.head;a.body=m.body;
                a.eligibility5a0=m.reached5a0;a.queueHead=s.route[0];a.track=m.track;a.index=m.index;a.shortTrack=0;
            }
            const int result=movingUnitAdmission(id,identity(c),direction,level,-1,1,world_,motion);
            if(decision)decision('D',result);return result;
        };
        const auto gate=[this,id,tick,&decision](auto x,auto y){refresh(tick);
            const bool result=checkMovementGates(id,{x,y},world_.gates);if(decision)decision('G',result);return result;};
        GroundDriveMovingWaitServices waiting;waiting.duration=inputs_.waitDuration;waiting.temporaryPadding=inputs_.actors.at(id).waitPadding;
        waiting.failedRoute=failedRoute; // Named failed-pathfinder/accessibility/mission services are supplied.
        const auto entry=inputs_.advancePolicy==OwnedUnitAdvancePolicy::ordinaryAdmission?
            processAdvanceAdmittedOrdinaryGroundDrive:processMovingResidentOrdinaryGroundDrive;
        return entry(state(id),data_,speed,tick,timerPadding,services,gate,admission,
            inputs_.actors.at(id).retry,wait[std::size_t(id)],waiting,actorStore,rampStore);
    }
};
}
