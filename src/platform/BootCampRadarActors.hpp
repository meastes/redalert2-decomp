// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "platform/BootCampWalkWorld.hpp"
#include "render/RadarActors.hpp"
namespace ra2 {
// Scoped host association, not a second actor/House simulation. All consumed
// fields belong to the existing Walk/Structure/type/mission House owners.
// Marker placement, palettes and original startup remain caller boundaries.
class BootCampRadarActors {
    BootCampWalkWorld& owner_;
    SurfaceMarkServices& marks_;
    RadarPixelActorProbes probes_;
    RadarColorWorld colors_;
    RadarPixelActorWorld actors_;
    RadarActorsBinding binding_;
    decltype(SurfaceMarkServices::houseIndex15F40) savedIndex_;
    UnitDiscoveryHouse& house(const void* p)const{
        for(const auto& [id,h]:owner_.missionWorld_->houses())
            if(p==&h.indexAlliance)return owner_.missionWorld_->house(id);
        throw std::invalid_argument("Foreign Boot Camp radar House");
    }
    const void* actorOwner(int id)const{
        const int key=owner_.actors_.contains(id)?owner_.actors_.at(id).object.mission.owner:
            owner_.missionWorld_->structureSight(id).discovery.owner;
        return key==-1?nullptr:owner_.visibilityWorld_->house(key);
    }
    RadarColorActor actor(const void* p)const{
        const int id=owner_.sightActorId(p);
        if(owner_.actors_.contains(id)){
            const auto& a=owner_.actors_.at(id);
            return {RadarColorActorKind::infantry,a.byte170,[this,id]{return actorOwner(id);},[this,id]()->const void*{
                const int key=owner_.actors_.at(id).alternateHouse410;
                return key==-1?nullptr:owner_.visibilityWorld_->house(key);
            }};
        }
        return {RadarColorActorKind::building,owner_.missionWorld_->structureExpirationState(id).byte170,
            [this,id]{return actorOwner(id);},{}};
    }
    const void* type(const void* p)const{
        const int id=owner_.sightActorId(p);
        return owner_.actors_.contains(id)?static_cast<const void*>(&owner_.type_):
            &owner_.missionWorld_->structureSightType(id);
    }
    const std::uint8_t& typeFlag(const void* p)const{
        if(p==&owner_.type_)return owner_.type_.radarFlag1ff;
        return owner_.missionWorld_->structureRadarTypeFlag(p);
    }
    RadarPixelTimer timer(const void* p)const{
        const int id=owner_.sightActorId(p);
        if(owner_.actors_.contains(id)){
            const auto& a=owner_.actors_.at(id);return {a.radarTimerStart13c,a.radarTimerRemaining144};
        }
        const auto& a=owner_.missionWorld_->structureSightState(id);
        return {a.radarTimerStart13c,a.radarTimerRemaining144};
    }
public:
    BootCampRadarActors(BootCampWalkWorld& owner,RadarPixelServices& pixels,
            SurfaceMarkServices& marks,const SchemeResolverWorld& schemes,
            const RadarPixelActorProbes& probes={}):owner_(owner),marks_(marks),probes_(probes),
        colors_{pixels.currentHouseA35DB4,[this](auto p){return actor(p);},[this](auto p){
            const auto& h=house(p);return RadarColorHouse{h.indexAlliance.countryIndex,h.indexAlliance.allianceMask};
        },{}},
        actors_{colors_,owner.missionWorld_->discoveryMode(),schemes,
            [this](auto p){return type(p);},[this](auto p)->const std::uint8_t&{return typeFlag(p);},
            [this](auto p){const auto& h=house(p);return RadarPixelHouseFields{h.human134,h.control135,h.radarColor55e9};},
            [this](auto p){return timer(p);}},binding_(pixels,actors_,probes_){
        if(&marks.schemesAB6EFC!=&schemes.registryAB6EFC||
           &pixels.frameA40D2C!=&owner.globals_.tick||
           pixels.currentHouseA35DB4!=owner.visibilityWorld_->house(owner.missionWorld_->currentHouse()))
            throw std::invalid_argument("Boot Camp radar needs shared scheme/frame and actual player House");
        decltype(savedIndex_) index=[this](auto p){return house(p).radarScheme15f40;};
        savedIndex_=std::move(marks_.houseIndex15F40);marks_.houseIndex15F40=std::move(index);
    }
    const RadarPixelActorWorld& world()const{return actors_;}
    ~BootCampRadarActors(){marks_.houseIndex15F40=std::move(savedIndex_);}
    BootCampRadarActors(const BootCampRadarActors&)=delete;
    BootCampRadarActors& operator=(const BootCampRadarActors&)=delete;
    BootCampRadarActors(BootCampRadarActors&&)=delete;
    BootCampRadarActors& operator=(BootCampRadarActors&&)=delete;
};
}
