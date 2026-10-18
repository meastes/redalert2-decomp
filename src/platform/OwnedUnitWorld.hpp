// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "assets/OwnedUnitProcesses.hpp"
#include "platform/TerrainUnitContext.hpp"
#include "sim/Simulation.hpp"

namespace ra2 {
// Host command records, not original mission/pathfinder state. There is no
// mirrored Drive: Process always consumes the actual membership-bound records.
struct OwnedUnitCommands {
    std::optional<Coord> navigationTarget;
    std::optional<std::uint16_t> pendingBodyTurn;
    bool manualTurret=false, turretTurning=false, stopRequested=false;
    bool operator==(const OwnedUnitCommands&) const=default;
};
struct OwnedUnitWorldActor {
    GroundDriveProcessState& state;
    Facing& turret;
    OwnedUnitCommands& commands;
    GroundDriveMovingWaitState& wait;
};
// A pure numeric service with an explicit shared immutable lifetime. This must
// not close over a live simulation/observer. Clones retain this owner, not the
// context's original supplied callbacks.
struct OwnedUnitWorldNumerics {
    std::shared_ptr<const void> owner;
    std::function<double(double)> squareRoot;
};
struct OwnedUnitWorldCall {
    GroundStateStore actorStore, rampStore, driveStore;
    std::function<void(int)> notify, failedRoute;
    std::function<void()> postCell, noRoute;
    std::function<void(char,int)> decision;
    PreparedUnitMembership::Query query;
    ScatterWorldTrace scatter;
};
enum class OwnedUnitPreviewStatus { accepted, rejected, unsupportedRoute, unsupportedAdmission };
struct OwnedUnitPreviewResult {
    OwnedUnitPreviewStatus status;
    int admission=-1;
};

// SDL-free composition owner. Borrowed actor views stay valid while this owner
// lives. Move the unique_ptr, never the owner. Not yet used by SDL/Simulation.
class OwnedUnitWorld {
    std::unique_ptr<TerrainUnitContext> context_;
    std::shared_ptr<const DriveData> data_;
    OwnedUnitWorldNumerics numerics_;
    OwnedUnitProcessesInputs inputs_;
    Facing turret0_;
    std::array<OwnedUnitCommands,2> commands_;
    std::unique_ptr<OwnedUnitProcesses> processes_;
    const OwnedUnitWorldCall* active_=nullptr;
    int selected_=-1;
    static void checkActor(int id){
        if(id!=0&&id!=1)throw std::invalid_argument("Unknown owned world actor");
    }
    void bind(){
        if(!context_||!context_->map||!context_->unit||!context_->parked||
           !context_->parked->turret||context_->admission||!data_||
           !numerics_.owner||!numerics_.squareRoot)
            throw std::invalid_argument("Owned world requires two explicit actors, turret, data and numeric owners without legacy admission");
        for(auto* service:{&context_->services,&context_->parked->services}){
            // Replace copied external effects. In particular, clone() may have
            // copied the old context's supplied notify/postCell/noRoute closures.
            service->advance.notify=[this](int n){if(active_&&active_->notify)active_->notify(n);};
            service->advance.postCell=[this]{if(active_&&active_->postCell)active_->postCell();};
            service->noRoute=[this]{if(active_&&active_->noRoute)active_->noRoute();};
            service->squareRoot=numerics_.squareRoot;
            service->advance.driveStore={};
        }
        processes_=std::make_unique<OwnedUnitProcesses>(context_->map->input(),*context_->unit,
            std::array<GroundDriveProcessState*,2>{&context_->state,&context_->parked->state},
            std::array<GroundDriveProcessServices,2>{context_->services,context_->parked->services},
            *data_,inputs_,[this](char k,Coord p){if(active_&&active_->query)active_->query(k,p);});
    }
public:
    OwnedUnitWorld(std::unique_ptr<TerrainUnitContext> context,std::shared_ptr<const DriveData> data,
        OwnedUnitWorldNumerics numerics,OwnedUnitProcessesInputs inputs,Facing turret0)
        :context_(std::move(context)),data_(std::move(data)),numerics_(std::move(numerics)),
         inputs_(inputs),turret0_(turret0){bind();}
    OwnedUnitWorld(const OwnedUnitWorld&)=delete;
    OwnedUnitWorld& operator=(const OwnedUnitWorld&)=delete;
    OwnedUnitWorld(OwnedUnitWorld&&)=delete;
    OwnedUnitWorld& operator=(OwnedUnitWorld&&)=delete;
    const TerrainUnitContext& context()const{return *context_;}
    OwnedUnitWorldActor actor(int id){
        checkActor(id);
        return {id?context_->parked->state:context_->state,
            id?*context_->parked->turret:turret0_,commands_[std::size_t(id)],processes_->wait[std::size_t(id)]};
    }
    int selected()const{return selected_;}
    bool hasScatter()const{return processes_->hasScatter();}
    const MapCellInput* movementTarget(int id)const{checkActor(id);return processes_->movementTarget(id);}
    const MapCellInput* pendingScatterRoute(int id)const{checkActor(id);return processes_->pendingScatterRoute(id);}
    void scatterRouted(int id){checkActor(id);processes_->scatterRouted(id);}
    void clearMovementTarget(int id){checkActor(id);processes_->clearTarget(id);}
    bool scatterRouteAllowed(int x,int y)const{return processes_->scatterRouteAllowed(x,y);}
    void select(int id){if(id!=-1)checkActor(id);selected_=id;}
    std::unique_ptr<OwnedUnitWorld> clone()const{
        auto base=context_->clone();
        // TerrainUnitContext is final and its clone preserves its dynamic type.
        std::unique_ptr<TerrainUnitContext> context(static_cast<TerrainUnitContext*>(base.release()));
        auto copy=std::make_unique<OwnedUnitWorld>(std::move(context),data_,numerics_,inputs_,turret0_);
        copy->commands_=commands_;copy->processes_->copyStateFrom(*processes_);copy->selected_=selected_;
        return copy;
    }
    bool process(int id,int speed,int tick,int timerPadding,const OwnedUnitWorldCall& call){
        checkActor(id);
        if(active_)throw std::logic_error("Owned world Process cannot reenter its owner");
        if(!call.failedRoute||!call.notify||!call.postCell||!call.noRoute)
            throw std::invalid_argument("Owned world requires explicit named Process services");
        struct Scope {
            const OwnedUnitWorldCall*& slot;
            explicit Scope(const OwnedUnitWorldCall*& s,const OwnedUnitWorldCall& c):slot(s){slot=&c;}
            ~Scope(){slot=nullptr;}
        } scope(active_,call);
        return processes_->process(id,speed,tick,timerPadding,call.actorStore,call.rampStore,
            call.driveStore,call.failedRoute,call.decision,call.scatter);
    }
    // The caller supplies command and both-actor scheduling policies on a fresh
    // owner. No preview is committed here; only domain refusals become results.
    OwnedUnitPreviewResult preview(const std::function<bool(OwnedUnitWorld&)>& operation)const{
        if(!operation)throw std::invalid_argument("Owned world preview requires an operation");
        auto copy=clone();
        try{return {operation(*copy)?OwnedUnitPreviewStatus::accepted:OwnedUnitPreviewStatus::rejected};}
        catch(const UnsupportedGroundRoute&){return {OwnedUnitPreviewStatus::unsupportedRoute};}
        catch(const UnsupportedGroundAdmission& e){return {OwnedUnitPreviewStatus::unsupportedAdmission,e.result};}
    }
    void turnTurret(int id,int delta,int tick){
        auto a=actor(id);a.commands.manualTurret=true;
        a.turret.setDesired(std::uint16_t(std::uint32_t(a.turret.desired)+std::uint32_t(delta)),tick);
    }
    void updateTurret(int id,int tick){
        auto a=actor(id);
        if(!a.commands.manualTurret&&!a.turret.rotating(tick)){
            const auto wanted=a.commands.navigationTarget?
                destinationDirection(data_->directionsToTargets,a.state.movement.actor.position,*a.commands.navigationTarget):
                a.state.movement.body.current(tick);
            a.turret.setDesired(wanted,tick);
        }
        a.commands.turretTurning=a.turret.rotating(tick);
    }
};
}
