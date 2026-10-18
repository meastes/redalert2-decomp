// SPDX-License-Identifier: GPL-3.0-or-later
#include "sim/InfantryPositionEffectsE1.hpp"
#include "sim/CellResidentKind6.hpp"
#include "sim/InfantryWeaponSelection.hpp"
#include "sim/PositionCloakEffect.hpp"
#include "sim/CellDirtyEffect.hpp"
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
using namespace ra2;
namespace {
void require(bool v){if(!v)throw std::invalid_argument("Infantry E1 position-effects fixture outside domain");}
template<class T>T take(std::istream& in){T v{};require(bool(in>>v));return v;}
void run(std::istream& in){
 require(take<char>(in)=='F');Coord p{take<int>(in),take<int>(in),take<int>(in)};int x=take<int>(in),y=take<int>(in),sa=take<int>(in),sc=take<int>(in),on=take<int>(in),permitted=take<int>(in);std::string extra;require(!(in>>extra)&&on>=0&&on<=1&&permitted>=0&&permitted<=1&&sa>=0&&sa<=255&&sc>=0&&sc<=255);
 const void* alt=nullptr;const void* effect=nullptr;const void* target=nullptr;std::int32_t mode=0,animation=-1,typeFootprint=0,state=0,turret=-1,kind=15;double rank=0.;std::int16_t footprint=0;std::uint8_t bridge=0,onMap=std::uint8_t(on),flag77=0,active=0,flag373=0,stateA=std::uint8_t(sa),stateC=std::uint8_t(sc);int missions=0,cells=0;int weapons[4]{};const std::uintptr_t cellIdentity=(y*512+x>=0&&y*512+x<262144)?7:8;
 InfantryWeaponSelectionType selectionType;selectionType.weapons={{{&weapons[0],0,0},{&weapons[1],0,0}}};selectionType.eliteWeapons={{{&weapons[2],0,0},{&weapons[3],0,0}}};
 InfantryPositionEffectsE1Services s;
 s.alternateQuery=[&](const void* q){std::cout<<"Q 0 ";InfantryWeaponSelectionServices ws;ws.type=[&]() -> const auto& {return selectionType;};ws.mission=[&]{return 2;};return selectInfantryWeaponForNullTarget({state,turret,rank,kind},q,ws);};
 s.mission=[&]{++missions;std::cout<<"m 2 ";return 2;};
 s.cellPoint=[&]{std::cout<<"P "<<x<<' '<<y<<' ';return TerrainCellPoint{std::int16_t(x),std::int16_t(y)};};
 s.cell=[&](TerrainCellPoint q){++cells;std::cout<<"C "<<q.x<<' '<<q.y<<' ';return InfantryPositionEffectsE1Cell{cellIdentity,q,0,0,nullptr};};
 CellResidentKind6State residentState;initializeCellResidentKind6(residentState);const void* residentHead=nullptr;
 s.findKind6=[&](std::uintptr_t c){require(c==cellIdentity);std::cout<<"6 7 ";return findCellResidentKind6(residentState,{residentHead},{});};
 s.permission=[=](TerrainCellPoint q,bool high){std::cout<<"B "<<q.x<<' '<<q.y<<' '<<high<<' ';return bool(permitted);};
 s.positionChild3b8=[&] {std::cout<<"E ";PositionCloakEffectServices cloak;cloak.cell=[&](TerrainCellPoint q){++cells;std::cout<<"C "<<q.x<<' '<<q.y<<' ';return PositionCloakEffectCell{cellIdentity,q,0};};cloak.actorPredicate280=[] {return false;};require(applyPositionCloakEffectPrefix({p,0},cloak)==PositionCloakEffectExit::CellMask);};
 s.dirty=[=](std::uintptr_t c){require(c==cellIdentity);std::cout<<"D 7 ";require(applyCellDirtyEffectPrefix({-1,0,0,0,false})==CellDirtyEffectExit::Overlay);};s.scratchStore=[](int v){std::cout<<"G "<<v<<' ';};
 applyInfantryPositionEffectsE1({p,alt,effect,target,mode,animation,footprint,footprint,bridge,onMap,flag77,active,flag373,stateA,stateC,typeFootprint},2,s);
 require(missions==4&&cells==1+3*on&&stateA==0&&stateC==0&&active==on*permitted);std::cout<<"X "<<unsigned(active)<<'\n';
}
void guards(){Coord p{};const void* n=nullptr;std::int32_t z=0,m=-1;std::int16_t w=0;std::uint8_t b=0;bool refused=false;try{applyInfantryPositionEffectsE1({p,n,n,n,z,m,w,w,b,b,b,b,b,b,b,z},2,{});}catch(const std::invalid_argument&){refused=true;}require(refused);std::cout<<"Infantry E1 position-effects guards PASS\n";}
}
int main(int argc,char** argv){try{if(argc==2&&std::string(argv[1])=="--guards"){guards();return 0;}require(argc==1);std::string line;while(std::getline(std::cin,line)){std::istringstream in(line);run(in);}return 0;}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
