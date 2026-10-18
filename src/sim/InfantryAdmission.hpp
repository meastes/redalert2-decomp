// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "sim/UnitAdmission.hpp"

namespace ra2 {
struct InfantryAdmissionActor {
    const std::uint8_t& flag32d;
    const std::uint8_t& flag370;
    const int& speedType5a4;
    const int& loadingA40774;
};
struct InfantryAdmissionServices {
    std::function<const int&(int)> overlay;
    // Registry+24 is distinct from the existing registry+28 destination.
    std::function<TerrainCellPoint(int)> registryOrigin;
    std::span<const std::uint32_t> speedBits;
    std::function<bool(int,std::uint8_t)> permission; // Direct Cell55A740, no map lookup.
    std::function<bool(int)> permissionOverride; // Foot4C8CA0, only after denied permission.
};
// Complete ordinary Infantry503190 paths with empty/self-only selected lists
// and absent overlays. World is the existing admission owner or borrowed view;
// Foot terrain, registry, neighbor, map/fallback and House helpers stay single.
// Unbound permission, other residents, overlays and hostile-owner weapon queries
// refuse. Initial associations/type/speed table remain supplied.
template<class World>
int ordinaryInfantryAdmission(int mover,int target,int direction,int level,int previous,
    int /*consult*/,World& w,InfantryAdmissionActor actor,const InfantryAdmissionServices& services){
    using namespace unit_admission_policy;
    if(!w.cells.contains(target)||!w.gates.cells.contains(target)||!w.gates.objects.contains(mover))
        throw std::invalid_argument("Infantry admission requires bound actor and Cell");
    const auto& t=w.cells.at(target);
    std::uint8_t elevated=std::uint8_t((t.flags&0x100u)&&(level==-1||absolute(sub(level,t.level))>1));
    auto occupation=std::uint8_t(t.occupation);bool bit5=(t.occupation&32u)!=0;int owner=t.owner;
    const int r=registry(target,w);
    if(direction==8){
        if(r==-1)return 7;
        if(!services.registryOrigin)throw std::invalid_argument("Infantry registry origin requires binding");
        return services.registryOrigin(r)!=w.registry[std::size_t(r)]->point?0:7;
    }
    const auto blocked=[&](int id,int d){
        if(id==-1)return false;
        const int n=absolute(sub(d,w.registry[std::size_t(id)]->direction));
        return n>2&&n<6&&direction!=-1;
    };
    if(blocked(r,direction))return 7;
    const int reverse=opposite(direction);
    if(blocked(registry(neighbor(target,reverse,w),w),reverse))return 7;
    // Infantry's own early success precedes the shared Foot terrain call.
    if(sub(level,t.level)>4)return 0;
    if(unitTerrainAdmission(target,direction,level,elevated,previous,w)==7)return 7;
    if(level!=-1&&(t.flags&0x100u)&&level==int(t.level)+4){
        occupation=std::uint8_t(t.elevatedOccupation);bit5=(t.elevatedOccupation&32u)!=0;owner=t.elevatedOwner;
    }
    if(actor.flag32d&&!actor.loadingA40774){
        if(!services.permission)throw std::invalid_argument("Infantry direct permission requires binding");
        if(!services.permission(target,1)){
            if(!services.permissionOverride)throw std::invalid_argument("Infantry permission override requires binding");
            if(!services.permissionOverride(mover))return 7;
        }
    }
    if(!services.overlay)throw std::invalid_argument("Infantry admission requires overlay owner");
    if(services.overlay(target)!=-1)throw std::invalid_argument("Infantry overlay admission requires recovery");
    int resident=elevated?t.elevatedHead:w.gates.cells.at(target).head;
    int count=0;
    while(resident!=-1){
        if(resident!=mover)throw std::invalid_argument("Infantry resident admission requires recovery");
        if(++count>1)throw std::invalid_argument("Cyclic Infantry admission self list");
        resident=w.gates.objects.at(resident).next;
    }
    if(!actor.flag370&&!elevated){
        const int index=signed32(std::uint32_t(t.land)*9u+std::uint32_t(actor.speedType5a4));
        if(index<0||std::size_t(index)>=services.speedBits.size())throw std::invalid_argument("Infantry terrain speed index");
        const auto bits=services.speedBits[std::size_t(index)];event(w,'S',index,signed32(bits));
        const auto magnitude=bits&0x7fffffffu;
        if(magnitude==0||magnitude>0x7f800000u)return 7; // equality or unordered, not positivity
    }
    if(bit5)return 2;
    if(owner!=-1){
        if(!indexAlly(w.gates.objects.at(mover).owner,owner,w))
            throw std::invalid_argument("Infantry hostile occupation weapon query requires recovery");
        if((occupation&0x1cu)==0x1cu)return 2; // actual count0; count3's result6 needs the resident join
    }else if((occupation&0x1cu)==0x1cu)return 7;
    return 0;
}
}
