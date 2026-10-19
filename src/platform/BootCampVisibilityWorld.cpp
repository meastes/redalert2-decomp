// SPDX-License-Identifier: GPL-3.0-or-later
#include "platform/BootCampVisibilityWorld.hpp"
#include "sim/CellVisibilityChange.hpp"
#include "sim/CellVisibilityDiscovery.hpp"
#include "sim/CellVisibilityMask.hpp"
#include "sim/Facing.hpp"
#include "sim/MapVisibility.hpp"
#include <cmath>
#include <sstream>
#include <stdexcept>

namespace ra2 {
namespace {
int slot(TerrainCellPoint point){return signed32(std::uint32_t(std::int32_t(point.y))*512u+std::uint32_t(std::int32_t(point.x)));}
}
BootCampVisibilityWorld::BootCampVisibilityWorld(const MissionDefinition& mission,const Ini& source,const Ini& rules,
        MutableUnitMap& map,BootCampMissionWorld& missionWorld,VisibilityData data):map_(map),startup_(initializeVisibilityStartup()),data_(data),
        table_(262144,nullptr),fallback_(map.fallback.input.flags),mission_(missionWorld),mapOrigin_(map.width-1),mapExtent_(map.height),
        heightDivisor_(map.levelHeight),revealByHeight_(rules.boolean("General","RevealByHeight")),
        allyReveal_(rules.boolean("General","AllyReveal")){
    if(map.slots.size()!=table_.size())throw std::invalid_argument("Boot Camp visibility requires complete map slots");
    cells_.reserve(map.cells.size());
    for(auto& cell:map.cells)cells_.emplace_back(cell.attributes.input.flags);
    for(std::size_t i=0;i<cells_.size();++i){
        const auto& input=map.cells[i].attributes.input;auto& output=cells_[i];
        output.point={input.position.x,input.position.y};output.level11b=std::int8_t(input.level);output.identity=int(i);
    }
    for(std::size_t i=0;i<map.slots.size();++i){const int id=map.slots[i];if(id>=0){if(std::size_t(id)>=cells_.size())throw std::invalid_argument("Boot Camp visibility Cell slot differs");table_[i]=&cells_[std::size_t(id)];}}
    fallback_.point={map.fallback.input.position.x,map.fallback.input.position.y};fallback_.level11b=std::int8_t(map.fallback.input.level);fallback_.identity=-1;
    for(const auto& [id,name]:mission.houses){
        if(id<0||id>=32)throw std::invalid_argument("Boot Camp visibility House outside supplied association");
        std::uint32_t allies=0;std::istringstream names(source.get(name,"Allies"));std::string token;
        while(std::getline(names,token,',')){
            const auto first=token.find_first_not_of(" \t\r\n");if(first==std::string::npos)continue;
            token=lower(token.substr(first,token.find_last_not_of(" \t\r\n")-first+1));
            for(const auto& [other,otherName]:mission.houses)if(token==lower(otherName))allies|=1u<<unsigned(other);
        }
        houses_.emplace(id,RevealAreaHouse{id,id,allies});
        if(lower(name)==lower(mission.player)){if(state_.currentHouse!=-1)throw std::invalid_argument("Repeated Boot Camp player House");state_.currentHouse=id;}
    }
    if(state_.currentHouse==-1)throw std::invalid_argument("Missing Boot Camp player House");
    for(const auto& definition:mission.actors){
        if(definition.kind!=MissionActorKind::Structure||lower(definition.tag)!="043bd15c")continue;
        if(definition.key!=1019675&&definition.key!=1019676)throw std::invalid_argument("Unexpected visibility objective structure");
        const TerrainCellPoint point{std::int16_t(definition.x),std::int16_t(definition.y)};
        const int index=slot(point);
        if(index<0||index>=int(table_.size())||!table_[std::size_t(index)])
            throw std::invalid_argument("Objective structure outside actual visibility Cells");
        auto& owner=*table_[std::size_t(index)];
        const auto inserted=residents_.emplace(definition.key,Resident{definition.key,owner.primaryResident,1,
            {definition.x*256+128,definition.y*256+128,int(owner.level11b)*map.levelHeight}});
        if(!inserted.second)throw std::invalid_argument("Repeated visibility objective structure");
        owner.primaryResident=definition.key;
    }
    if(residents_.size()!=2)throw std::invalid_argument("Boot Camp visibility requires two objective structures");
    state_.residentCount=residents_.size();state_.fallbackPoint=fallback_.point;
}
CellVisibilityState& BootCampVisibilityWorld::cell(TerrainCellPoint point){
    const int index=slot(point);CellVisibilityState* found=nullptr;
    if(index>=0&&index<int(table_.size()))found=table_[std::size_t(index)];
    if(!found){map_.fallback.input.position={point.x,point.y};fallback_.point=point;++state_.fallbackStores;state_.fallbackPoint=point;found=&fallback_;}
    ++state_.mapQueries;state_.lastCell=found->identity;return *found;
}
const CellVisibilityState& BootCampVisibilityWorld::identity(int id)const{
    if(id==-1)return fallback_;if(id<0||std::size_t(id)>=cells_.size())throw std::invalid_argument("Foreign visibility Cell identity");return cells_[std::size_t(id)];
}
const CellVisibilityState& BootCampVisibilityWorld::at(TerrainCellPoint point)const{
    const int index=slot(point);if(index<0||index>=int(table_.size())||!table_[std::size_t(index)])throw std::invalid_argument("Missing actual visibility Cell");return *table_[std::size_t(index)];
}
bool BootCampVisibilityWorld::change(TerrainCellPoint point,int house,std::uint32_t childArgument,std::uint32_t refreshRules){
    if(house!=state_.currentHouse)
        throw std::invalid_argument("Boot Camp visibility supports only the current player House");
    (void)at(point);
    CellVisibilityMaskWorld mask{table_,&fallback_};
    mask.fallbackStore=[this](TerrainCellPoint p){map_.fallback.input.position={p.x,p.y};++state_.fallbackStores;state_.fallbackPoint=p;};
    mask.query=[this](TerrainCellPoint,int id){++state_.mapQueries;state_.lastCell=id;};
    CellVisibilityChangeWorld world{table_,&fallback_};
    world.fallbackStore=mask.fallbackStore;world.query=mask.query;
    CellVisibilityChangeServices services;
    services.visibilityValue=[this,&mask](TerrainCellPoint p,bool mode){++state_.maskCalls;return std::uint8_t(cellVisibilityMask(p,mode,data_.maskResults,mask));};
    services.redraw=[this](int id){++state_.redraws;state_.lastCell=id;};
    services.refresh=[this](int id){++state_.refreshes;state_.lastCell=id;};
    services.discover=[this](int starting,int discoverer,bool notify){
        ++state_.discoveryParents;
        CellVisibilityDiscoveryServices discovery;
        discovery.point=[this](int id){return identity(id).point;};
        discovery.cellAt=[this](TerrainCellPoint p){return cell(p).identity;};
        discovery.level=[this](int id){return identity(id).level11b;};
        discovery.notifyCell=[this](TerrainCellPoint){++state_.cellNotifications;};
        discovery.residents=[this](int cellId){
            CellClosestResidentServices out;out.head=[this,cellId](bool elevated){const auto& c=identity(cellId);return elevated?c.elevatedResident:c.primaryResident;};
            out.flags=[this](int id){return residents_.at(id).flags14;};out.next=[this](int id){return residents_.at(id).next;};
            out.coordinates=[this](int id){return residents_.at(id).coordinates;};out.squareRoot=[](double value){return std::sqrt(value);};out.memberLimit=residents_.size();return out;
        };
        discovery.discoveredBy=[this](int resident,int h){
            if(h!=state_.currentHouse)throw std::invalid_argument("Visibility discovery House changed during dispatch");
            if(mission_.discoverStructure(resident)){++state_.discoveredResidents;state_.lastResident=resident;}
        };
        discoverVisibleCellResidents(starting,discoverer,notify,discovery);
    };
    ++state_.reveals;
    return changeCellVisibility(point,house,childArgument,world,refreshRules,services);
}
bool BootCampVisibilityWorld::visible(Coord coordinates,bool secondary){
    MapVisibilityWorld world;world.direction3={1,1}; // Independently verified491620 direction3, not spread order.
    world.borrowedCell=[this](TerrainCellPoint point){const auto& c=cell(point);return MapVisibilityCell{c.point,c.flags12c,c.flags140};};
    MapVisibilityState state{visibilityHeightDivisor_,0,0,mission_.house(state_.currentHouse).field13d}; // Mode/override remain supplied.
    return secondary?mapSecondaryVisibility(coordinates,state,world):mapPrimaryVisibility(coordinates,state,world);
}
bool BootCampVisibilityWorld::reveal(TerrainCellPoint point,int house,std::uint32_t refreshRules){
    return change(point,house,0,refreshRules);
}
const void* BootCampVisibilityWorld::house(int identity)const{
    const auto found=houses_.find(identity);if(found==houses_.end())throw std::invalid_argument("Foreign Boot Camp visibility House");return &found->second;
}
void BootCampVisibilityWorld::revealSight(const TechnoSightRequest& request,std::uint32_t refreshRules){
    const auto* requested=static_cast<const RevealAreaHouse*>(request.house);
    const auto current=houses_.find(state_.currentHouse);
    if(current==houses_.end()||requested!=&current->second)
        throw std::invalid_argument("Boot Camp sight composition supports only the current player House");
    RevealAreaWorld world{mapOrigin_,mapExtent_,table_,table_,&fallback_};
    world.fallbackStore=[this](char,TerrainCellPoint p){map_.fallback.input.position={p.x,p.y};++state_.fallbackStores;state_.fallbackPoint=p;};
    world.query=[this](char,TerrainCellPoint,int id){++state_.mapQueries;state_.lastCell=id;};
    RevealAreaTables tables{startup_.radiusCounts,startup_.offsets,startup_.heightOffsets};
    RevealAreaState state{heightDivisor_,startup_.heightProjectionScale,revealByHeight_,allyReveal_,const_cast<RevealAreaHouse*>(&current->second)};
    RevealAreaServices services;
    services.housePredicate=[](const RevealAreaHouse& a,const RevealAreaHouse& b){return (a.allianceMask&(1u<<unsigned(b.countryIndex&31)))!=0;};
    services.squareRoot=[](double value){return std::sqrt(value);};
    services.fogCell=[](TerrainCellPoint,const RevealAreaHouse&){throw std::invalid_argument("Fog child is outside Boot Camp ordinary sight composition");};
    services.revealCell=[this,refreshRules](TerrainCellPoint point,const RevealAreaHouse& h,std::uint32_t child){(void)change(point,h.identity,child,refreshRules);};
    ++state_.revealAreas;if(std::uint8_t(request.fixed2))++state_.sightRemovals;else ++state_.sightAdds;
    revealArea(request.coordinates,request.range,const_cast<RevealAreaHouse*>(requested),request.forwarded1,
        request.forwarded2,request.fixed0,request.fixed1,request.fixed2,world,tables,state,services);
}
void BootCampVisibilityWorld::refreshPostSight(Coord coordinates,std::int32_t innerRadius,
        std::int32_t outerRadius,std::uint32_t disabled){
    CellVisibilityMaskWorld mask{table_,&fallback_};
    mask.fallbackStore=[this](TerrainCellPoint p){map_.fallback.input.position={p.x,p.y};++state_.fallbackStores;state_.fallbackPoint=p;};
    mask.query=[this](TerrainCellPoint,int id){++state_.mapQueries;state_.lastCell=id;};
    PostSightRefreshWorld world{table_,&fallback_};world.fallbackStore=mask.fallbackStore;world.query=mask.query;
    PostSightRefreshServices services;
    services.visibilityMask=[this,&mask](TerrainCellPoint point){++state_.maskCalls;return std::uint8_t(cellVisibilityMask(point,false,data_.maskResults,mask));};
    services.redraw=[this](int id){++state_.redraws;state_.lastCell=id;};
    ++state_.postSightCalls;
    refreshPostSightVisibility(coordinates,innerRadius,outerRadius,disabled,world,startup_,services);
}
}
