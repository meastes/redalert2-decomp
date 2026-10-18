// SPDX-License-Identifier: GPL-3.0-or-later
#include "sim/InfantryUpdatePositionE1.hpp"
#include "sim/CellResidentKind6.hpp"
#include "sim/InfantryWeaponSelection.hpp"
#include "sim/PositionCloakEffect.hpp"
#include "sim/CellDirtyEffect.hpp"
#include <bit>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
using namespace ra2;
namespace {
void require(bool v){if(!v)throw std::invalid_argument("Infantry E1 joined fixture outside domain");}
template<class T>T take(std::istream& in){T v{};require(bool(in>>v));return v;}
void run(std::istream& in){
 require(take<char>(in)=='J');Coord p{take<int>(in),take<int>(in),take<int>(in)},target{take<int>(in),take<int>(in),take<int>(in)};int range=take<int>(in),queued=take<int>(in),on=take<int>(in),sa=take<int>(in),sc=take<int>(in),permitted=take<int>(in);std::string extra;require(!(in>>extra)&&on>=0&&on<=1&&permitted>=0&&permitted<=1&&sa>=0&&sa<=255&&sc>=0&&sc<=255);
 const void* targetId=&target;const void* alt=nullptr;const void* locomotor=&range;const void* effect=nullptr;const void* eventTarget=nullptr;std::int32_t mode=0,animation=-1,typeFootprint=0,state=0,turret=-1,kind=15;double rank=0.;std::int16_t footprint=0;std::uint8_t bridge=0,onMap=std::uint8_t(on),special=0,typeSpecial=0,flag77=0,active=0,flag373=0,stateA=std::uint8_t(sa),stateC=std::uint8_t(sc);int missions=0,parentCells=0,effectCells=0;int weapons[4]{};const auto word=[](int v){return std::bit_cast<std::int16_t>(std::uint16_t(v/256));};const int index=int(word(p.y))*512+int(word(p.x));const std::uintptr_t effectCellIdentity=(index>=0&&index<262144)?1:3;
 InfantryWeaponSelectionType selectionType;selectionType.weapons={{{&weapons[0],0,0},{&weapons[1],0,0}}};selectionType.eliteWeapons={{{&weapons[2],0,0},{&weapons[3],0,0}}};
 InfantryUpdatePositionE1Services u;
 CellResidentKind6State residentState;initializeCellResidentKind6(residentState);const void* residentHead=nullptr;
 u.mission=[&]{++missions;std::cout<<"m 2 ";return 2;};u.cell=[&](const Coord& q){++parentCells;std::cout<<"C "<<q.x<<' '<<q.y<<' '<<q.z<<' ';return std::uintptr_t(q.x==target.x&&q.y==target.y&&q.z==target.z?2:1);};u.cellValue=[](auto c){std::cout<<"V "<<c<<" 7 ";return 7;};u.findKind6=[&](auto c){std::cout<<"6 "<<c<<' ';return findCellResidentKind6(residentState,{residentHead},{});};u.findKind2=[](auto c,bool h){std::cout<<"2 "<<c<<' '<<h<<' ';return nullptr;};u.findKind1=[](auto c,bool h){std::cout<<"1 "<<c<<' '<<h<<' ';return nullptr;};u.targetKind=[](const void*){std::cout<<"K 11 ";return 11;};u.targetCoordinates=[&](const void*){std::cout<<"T "<<target.x<<' '<<target.y<<' '<<target.z<<' ';return target;};u.locomotorPredicate=[](const void*){std::cout<<"L 1 ";return true;};u.sight.missionTransition=[] {std::cout<<"M ";};u.sight.removeSight=[](auto a,auto b,auto c,auto d){std::cout<<"R "<<a<<' '<<b<<' '<<c<<' '<<d<<' ';};u.sight.addSight=[](auto a,auto b,auto c,auto d){std::cout<<"A "<<a<<' '<<b<<' '<<c<<' '<<d<<' ';};u.sight.postSight=[](Coord q,auto a,int r,auto b){std::cout<<"P "<<q.x<<' '<<q.y<<' '<<q.z<<' '<<a<<' '<<r<<' '<<b<<' ';};
 InfantryPositionEffectsE1Services e;e.alternateQuery=[&](const void* q){std::cout<<"Q "<<std::uintptr_t(q)<<' ';InfantryWeaponSelectionServices ws;ws.type=[&]() -> const auto& {return selectionType;};ws.mission=[&]{return 2;};return selectInfantryWeaponForNullTarget({state,turret,rank,kind},q,ws);};e.mission=[&]{++missions;std::cout<<"m 2 ";return 2;};e.cellPoint=[&]{auto q=TerrainCellPoint{word(p.x),word(p.y)};std::cout<<"p "<<q.x<<' '<<q.y<<' ';return q;};e.cell=[&](TerrainCellPoint q){++effectCells;std::cout<<"c "<<q.x<<' '<<q.y<<' ';return InfantryPositionEffectsE1Cell{effectCellIdentity,q,0,0,nullptr};};e.findKind6=[&](auto c){require(c==effectCellIdentity);std::cout<<"e6 1 ";return findCellResidentKind6(residentState,{residentHead},{});};e.permission=[=](auto q,bool h){std::cout<<"B "<<q.x<<' '<<q.y<<' '<<h<<' ';return bool(permitted);};e.positionChild3b8=[&] {std::cout<<"E ";PositionCloakEffectServices cloak;cloak.cell=[&](TerrainCellPoint q){++effectCells;std::cout<<"c "<<q.x<<' '<<q.y<<' ';return PositionCloakEffectCell{effectCellIdentity,q,0};};cloak.actorPredicate280=[] {return false;};require(applyPositionCloakEffectPrefix({p,0},cloak)==PositionCloakEffectExit::CellMask);};e.dirty=[=](auto c){require(c==effectCellIdentity);std::cout<<"D 1 ";require(applyCellDirtyEffectPrefix({-1,0,0,0,false})==CellDirtyEffectExit::Overlay);};e.scratchStore=[](int v){std::cout<<"G "<<v<<' ';};
 updateInfantryPositionE1WithEffects({p,queued,targetId,alt,locomotor,range,bridge,onMap,special,typeSpecial},{p,alt,effect,eventTarget,mode,animation,footprint,footprint,bridge,onMap,flag77,active,flag373,stateA,stateC,typeFootprint},2,u,e);
 require(missions==7+4*on&&parentCells==3&&effectCells==4*on&&stateA==(on?0:sa)&&stateC==(on?0:sc)&&active==on*permitted);std::cout<<"X "<<unsigned(active)<<'\n';
}
void guards(){Coord a{},b{};const void* n=nullptr;std::int32_t z=0,m=-1;std::int16_t w=0;std::uint8_t q=0;InfantryUpdatePositionE1Services u;InfantryPositionEffectsE1Services e;bool refused=false;try{updateInfantryPositionE1WithEffects({a,z,n,n,n,z,q,q,q,q},{b,n,n,n,z,m,w,w,q,q,q,q,q,q,q,z},2,u,e);}catch(const std::invalid_argument&){refused=true;}require(refused);std::cout<<"Infantry E1 joined guards PASS\n";}
}
int main(int argc,char** argv){try{if(argc==2&&std::string(argv[1])=="--guards"){guards();return 0;}require(argc==1);std::string line;while(std::getline(std::cin,line)){std::istringstream in(line);run(in);}return 0;}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
