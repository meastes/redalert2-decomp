// SPDX-License-Identifier: GPL-3.0-or-later
#include "sim/UnitMembership.hpp"
#include <bit>
#include <stdexcept>
namespace ra2 {
namespace {
template<class F>const F& require(const F& f){
    if(!f)throw std::invalid_argument("Reached missing Unit membership service");return f;
}
std::uint32_t pointBits(TerrainCellPoint p){return std::uint16_t(p.x)|(std::uint32_t(std::uint16_t(p.y))<<16);}
TerrainCellPoint add(TerrainCellPoint a,TerrainCellPoint b){
    return {std::bit_cast<std::int16_t>(std::uint16_t(int(a.x)+b.x)),
            std::bit_cast<std::int16_t>(std::uint16_t(int(a.y)+b.y))};
}
}
void UnitMembershipWorld::event(char k,int a,int b)const{if(trace)trace(k,a,b);}
void UnitMembershipWorld::write(int id,int off,std::uint32_t v)const{if(store)store(id,off,v);}
void UnitMembershipWorld::occupation(int id,bool mark){
    auto& a=actors.at(id);
    if(!a.eligible)return;
    // The original makes a local copy, after visibility notification/eligibility.
    const Coord position=a.position;
    require(services.occupation)(id,position,mark);
}
void UnitMembershipWorld::cellInsert(int id,int cellId){
    event('C',1,cellId);
    auto& cell=cells.at(cellId);
    if(id==-1)return;
    auto& a=actors.at(id);const bool alternate=a.alternate!=0;
    auto& head=alternate?cell.alternateHead:cell.head;
    if(head==-1||actors.at(head).next!=id){
        a.next=head;write(id,0x30,std::uint32_t(head));
        head=id;write(100+cellId,alternate?0xe8:0xe4,std::uint32_t(id));
    }
    const auto center=[&]{
        // Coordinates are saved before floor; a second query recomputes them.
        const auto p=cell.point;
        const int z=require(services.centerFloor)(cellId);
        return Coord{int(p.x)*256+128,int(p.y)*256+128,z};
    };
    const bool first=(require(services.visible)(center())&255)!=0;
    const bool second=first?false:(require(services.visibleSecondary)(center())&255)!=0;
    if((!first&&!second)||services.visibilityGate!=0)
        require(services.notify)(id,services.notificationArgument);
    occupation(id,true);
}
void UnitMembershipWorld::cellRemove(int id,int cellId){
    event('C',0,cellId);
    auto& cell=cells.at(cellId);
    if(id==-1)return;
    auto& a=actors.at(id);const bool alternate=a.alternate!=0;
    auto& head=alternate?cell.alternateHead:cell.head;
    bool found=false;
    if(head==id){head=a.next;write(100+cellId,alternate?0xe8:0xe4,std::uint32_t(head));found=true;}
    else {
        int before=head;std::size_t visits=0;
        while(before!=-1){
            if(++visits>actors.size())throw std::invalid_argument("Cyclic Unit membership outside valid profile");
            auto& previous=actors.at(before);
            if(previous.next==id){previous.next=a.next;write(before,0x30,std::uint32_t(previous.next));found=true;break;}
            before=previous.next;
        }
    }
    if(found){a.next=-1;write(id,0x30,0xffffffffu);}
    // Unmark even on a membership miss. No reference counts or deduplication.
    occupation(id,false);
}
void UnitMembershipWorld::mapChange(int id,TerrainCellPoint origin,bool insert){
    event('M',int(insert),id);
    if(id==-1)return;
    auto& a=actors.at(id);
    if(!a.typeMapFlag)return;
    // Actual nonnull Drive layer is 2 in this profile.
    event('F');
    if(!(foundation.objectFlag&1)){
        foundation.objectFlag|=1;write(200,0,foundation.objectFlag);
        foundation.fallback={32767,32767};write(200,4,pointBits(foundation.fallback));event('A',0);
    }
    event('U');
    if(!(foundation.unitFlag&1)){
        foundation.unitFlag|=1;write(200,8,foundation.unitFlag);
        foundation.unit[0]={0,0};write(200,12,0);
        foundation.unit[1]={32767,32767};write(200,16,pointBits(foundation.unit[1]));event('A',1);
    }
    event('B',32);
    // The actual bounded copy uses 32 slots. Only the initialized stock two-word
    // list is admitted here; its sentinel terminates before the truncation path.
    if(foundation.unit!=std::array<TerrainCellPoint,2>{{{0,0},{32767,32767}}})
        throw std::invalid_argument("Nonstock Unit foundation outside verified profile");
    const auto p=add(origin,foundation.unit[0]);const int index=int(p.y)*512+int(p.x);
    if(index<0||index>=262144)throw std::invalid_argument("Unit membership speculative slot outside native domain");
    auto slot=slots.find(index);
    if(slot==slots.end())return;
    const int cellId=slot->second;
    if(insert)cellInsert(id,cellId);else cellRemove(id,cellId);
    // Reload the slot after Cell/visibility/occupation effects, preserving a
    // changed identity or the shared fallback, rather than reusing cellId.
    slot=slots.find(index);const int current=slot==slots.end()?fallbackCell:slot->second;
    if(slot==slots.end()){
        cells.at(fallbackCell).point=p;write(100+fallbackCell,0x24,pointBits(p));
    }
    require(services.recalculate)(current,-1);
}
void UnitMembershipWorld::mapInsert(int id,TerrainCellPoint p){mapChange(id,p,true);}
void UnitMembershipWorld::mapRemove(int id,TerrainCellPoint p){mapChange(id,p,false);}
}
