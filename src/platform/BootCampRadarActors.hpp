// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "platform/BootCampWalkWorld.hpp"
#include "render/RadarActors.hpp"
#include "render/RadarActorMarkers.hpp"
#include "render/RadarActorPlacement.hpp"
#include "render/RadarStorage.hpp"
namespace ra2 {
// Scoped host association, not a second actor/House simulation. All consumed
// fields belong to the existing Walk/Structure/type/mission House owners.
// Marker placement, palettes and original startup remain caller boundaries.
class BootCampRadarActors {
    BootCampWalkWorld& owner_;
    RadarPixelServices& pixels_;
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
            const RadarPixelActorProbes& probes={}):owner_(owner),pixels_(pixels),marks_(marks),probes_(probes),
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
    // Pure borrowed associations for explicit marker operations. Stock kind2C
    // is constant15/6; clamped1A0/1A4 remain on the actual actor owners.
    RadarMarkerBucketServices markerServices(){
        RadarMarkerBucketServices s;
        s.kind2C=[this](auto p){const auto id=owner_.sightActorId(p);return owner_.actors_.contains(id)?15:6;};
        s.owner1B4=[this](auto p){return actorOwner(owner_.sightActorId(p));};
        s.position=[this](auto p){const auto id=owner_.sightActorId(p);
            if(owner_.actors_.contains(id)){auto& a=owner_.actors_.at(id);return RadarMarkerPosition{a.radarX1a0,a.radarY1a4};}
            auto& a=owner_.missionWorld_->structureSight(id).fields;return RadarMarkerPosition{a.radarX1a0,a.radarY1a4};
        };return s;
    }
    // Explicit complete caller composition, with synchronous actual-owner lifetime.
    void updateMarker(RadarStorage& storage,const void* p,RadarActorMarkerOperation op){
        const auto id=owner_.sightActorId(p);
        auto fields=[&]()->RadarActorMarkerFields{
            if(owner_.actors_.contains(id)){auto& a=owner_.actors_.at(id);
                return {a.radarX1a0,a.radarY1a4,a.radarRegistered37b};}
            auto& a=owner_.missionWorld_->structureSight(id).fields;
            return {a.radarX1a0,a.radarY1a4,a.radarRegistered37b};
        }();
        const auto markers=markerServices();RadarActorMarkerServices services;
        services.insert631910=[&](auto actor,auto x,auto y){storage.insertMarker(actor,x,y,colors_.currentA35DB4,markers);};
        services.remove631AF0=[&](auto actor,auto x,auto y){storage.removeMarker(actor,x,y,colors_.currentA35DB4,markers);};
        services.dirty632620=[&](auto point){storage.queueDirtyPoint(point);};
        services.shape6328D0=[&](auto actor)->const RadarShapeVector&{
            const auto key=owner_.sightActorId(actor);
            return radarActorFootprint(storage.shapeBuckets(),owner_.missionWorld_->structureSightType(key).radarFootprintC78);
        };
        if(owner_.actors_.contains(id))infantryRadarMarker(op,p,fields,services);
        else buildingRadarMarker(op,p,fields,services);
    }
    // Explicit complete parent seam, never called by Walk/arrival/SDL. The
    // permission/status, screen and remaining child boundaries must be supplied.
    void placeMarker(RadarStorage& storage,const void* p,std::uint32_t argument,
            const std::int32_t& loading,RadarActorPlacementServices services){
        const auto id=owner_.sightActorId(p);
        auto fields=[&]()->RadarActorPlacementFields{
            if(owner_.actors_.contains(id)){auto& a=owner_.actors_.at(id);
                return {a.ground.position,a.object.mission.current373,{a.radarX1a0,a.radarY1a4,a.radarRegistered37b},
                    a.object.flags14,a.secondary574,[this,id]{return actorOwner(id);},a.radarTimerStart13c,a.radarTimerRemaining144};}
            auto resident=owner_.missionWorld_->structureResident(id);
            auto sight=owner_.missionWorld_->structureSight(id);auto& a=sight.fields;
            return {resident.position88,sight.discovery.current373,{a.radarX1a0,a.radarY1a4,a.radarRegistered37b},
                resident.flags14,a.radarSecondary574,[this,id]{return actorOwner(id);},a.radarTimerStart13c,a.radarTimerRemaining144};
        }();
        // Direct48-to-owned-coordinate association remains supplied; the query
        // itself is the existing actual map visibility predicate when bound.
        services.coordinates48=[&]{return fields.coordinates88;};
        services.discovery568140=[&](auto point){
            return std::uint32_t(owner_.visibilityWorld_->visible(point,false));
        };
        services.kind2C=[&]{return owner_.actors_.contains(id)?15:6;};
        services.remove424=[&]{updateMarker(storage,p,RadarActorMarkerOperation::remove);};
        services.insert420=[&]{updateMarker(storage,p,RadarActorMarkerOperation::insert);};
        services.dirty428=[&]{updateMarker(storage,p,RadarActorMarkerOperation::dirty);};
        services.flashDivisor90=pixels_.flashDivisor90;
        placeActorRadar(argument,fields,{loading,owner_.globals_.tick,colors_.currentA35DB4},services);
    }
    ~BootCampRadarActors(){marks_.houseIndex15F40=std::move(savedIndex_);}
    BootCampRadarActors(const BootCampRadarActors&)=delete;
    BootCampRadarActors& operator=(const BootCampRadarActors&)=delete;
    BootCampRadarActors(BootCampRadarActors&&)=delete;
    BootCampRadarActors& operator=(BootCampRadarActors&&)=delete;
};
}
