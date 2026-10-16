// SPDX-License-Identifier: GPL-3.0-or-later
#include "sim/UnitNextCell.hpp"
#include <bit>
#include <stdexcept>
namespace ra2 {
namespace {
void event(UnitAdmissionWorld& w,char k,int id=0,int a=0,int b=0){if(w.trace)w.trace(k,id,a,b);}
int lookup(TerrainCellPoint p,UnitAdmissionWorld& w){
    event(w,'L',p.x,p.y);
    const int index=int(p.y)*512+int(p.x);
    const int id=index>=0&&index<262144?w.gates.slots[std::size_t(index)]:-1;
    if(id!=-1){
        if(!w.cells.contains(id)||!w.gates.cells.contains(id))
            throw std::invalid_argument("Noncanonical next-Cell slot");
        return id;
    }
    w.gates.cells.at(w.gates.fallbackCell).point=p;event(w,'F',p.x,p.y);
    return w.gates.fallbackCell;
}
std::int16_t cell(int n){return std::bit_cast<std::int16_t>(std::uint16_t(n/256));}
}
void ordinaryUnitNextCell(int mover,const UnitNextCellActor& actor,TerrainCellPoint point,
    std::uint8_t warning,UnitAdmissionWorld& w){
    if(w.gates.slots.size()!=262144||!w.objects.contains(mover)||!w.gates.objects.contains(mover)||
       w.gates.objects.at(mover).kind!=1||!w.cells.contains(w.gates.fallbackCell)||
       !w.gates.cells.contains(w.gates.fallbackCell))
        throw std::invalid_argument("Unit next-Cell map/actor outside domain");
    const int target=lookup(point,w);
    bool elevated=false;
    if(w.cells.at(target).flags&0x100){
        if(actor.bridge79)elevated=true;
        else{
            event(w,'C',mover);
            const int current=lookup({cell(actor.location.x),cell(actor.location.y)},w);
            elevated=int(w.cells.at(current).level)==int(w.cells.at(target).level)+4;
        }
    }
    if(!w.objects.at(mover).crusher){
        // Actual ability17 with the supplied unpromoted 0.0 state. Both original
        // promotion predicates execute; no type ability table is consulted.
        event(w,'b',mover,17);event(w,'v',mover,1);event(w,'v',mover,2);
        return;
    }
    if(!warning)throw std::invalid_argument("Next-Cell crushing/list branch unsupported");
    const auto& c=w.cells.at(target);
    const auto occupation=elevated?c.elevatedOccupation:c.occupation;
    event(w,'S',target,elevated?1:0,int(occupation&0x1f));
    if(occupation&0x1f)throw std::invalid_argument("Next-Cell warning delivery unsupported");
}
}
