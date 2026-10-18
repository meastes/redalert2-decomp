// SPDX-License-Identifier: GPL-3.0-or-later
#include "sim/WalkHead.hpp"
#include "assets/InfantrySubcellData.hpp"
#include "assets/MovementData.hpp"
#include "assets/PreparedData.hpp"
#include "render/Lighting.hpp"
#include "render/VoxelRaster.hpp"
#include <bit>
#include <cfenv>
#include <cmath>
#include <iostream>
#include <sstream>
using namespace ra2;
template<class... T>void event(T... args){((std::cout<<args<<' '),...);}
struct Cell {
    WalkMovementCell movement;std::uint32_t ground,elevated;int house,elevatedHouse,overlay=-1;
    WalkHeadCell view(){return {{ground,elevated,movement.flags,house,elevatedHouse},overlay};}
};
int add(int a,int b){return signed32(std::uint32_t(a)+std::uint32_t(b));}
int identity(Coord p){return (p.x/256 ^ p.y/256)&1;}
void guards(){
    ActorGroundState ground{{192,192,0}};Facing body;int frozen=0;double percent=.375;
    std::uint8_t a=17,b=23,transition=197,on=0,z=0;std::int8_t secondary=-1;
    WalkMovementState w{{448,192,0},{},173,197,255};std::array<std::int32_t,24> route;route.fill(-1);route[0]=2;
    TerrainCellPoint cellPoint{};WalkArrivalContext arrival{{route,cellPoint,on,z,z,secondary},{}};
    DirectionData direction;WalkMovementNumerics n{direction,0,[](double x){return std::sqrt(x);}};WalkMovementServices s;
    Cell cell{{0,0},0,0,3,7};UnitDiscoveryActor mission;mission.mission98=2;const void* target=nullptr;
    InfantrySubcellData data;OriginalRandomState random;int house=3,height=104;
    WalkHeadInputs inputs{data,random,house,height,height,height};WalkHeadServices hs;
    hs.cell=[&](const Coord&){return cell.view();};hs.floor=[](const Coord&){return 0;};hs.squareRoot=n.squareRoot;
    WalkQueuedContext q{{ground.position,mission,target},inputs,hs,transition,{}, {}};
    WalkMovementActor actor{ground,body,frozen,percent,a,b};
    bool refused=false;try{processCommittedWalk(w,actor,n,s,0,104);}catch(const std::invalid_argument&){refused=true;}
    if(!refused||w.inProcessing35!=1)throw std::logic_error("Legacy empty-head guard changed");
    int queries=0;q.coordinateCell=[&](const Coord&)->WalkMovementCell&{++queries;return cell.movement;};
    s.lookup=[&](TerrainCellPoint)->WalkMovementCell&{return cell.movement;};
    q.admission=[](WalkMovementCell&,int,int,int,int){return 7;};
    refused=false;try{processQueuedWalk(w,actor,n,s,arrival,q,0);}catch(const std::invalid_argument&){refused=true;}
    if(!refused||queries!=3||w.head!=Coord{}||percent!=.375||transition!=197)
        throw std::logic_error("Nonzero Infantry admission must not become success");
    q.admission=[](WalkMovementCell&,int,int,int,int){return 0;};
    if(processQueuedWalk(w,actor,n,s,arrival,q,0)!=173||ground.position!=Coord{192,192,0}||w.head!=Coord{448,192,0}||w.inProcessing35||w.reallyMoving36!=1||b!=23||percent!=.375)
        throw std::logic_error("Off-map preparation must skip interpolation, percentage and57A clear");
    for(int dir:{-1,8}) {
        w.head={};route[0]=dir;queries=0;refused=false;
        try{processQueuedWalk(w,actor,n,s,arrival,q,0);}catch(const std::invalid_argument&){refused=true;}
        if(!refused||queries)throw std::logic_error("Unjoined route/special child made queries");
    }
    auto other=ground.position; // ownership is checked before mutation
    WalkQueuedContext wrong{{other,mission,target},inputs,hs,transition,q.coordinateCell,q.admission};
    w.inProcessing35=197;refused=false;
    try{processQueuedWalk(w,actor,n,s,arrival,wrong,0);}catch(const std::invalid_argument&){refused=true;}
    if(!refused||w.inProcessing35!=197)throw std::logic_error("Different head/movement actor accepted");
    std::cout<<"6 queued Walk guards PASS\n";
}
int main(int argc,char** argv){try{
    if(argc==2&&std::string(argv[1])=="--guards"){guards();return 0;}
    if(argc!=5)throw std::invalid_argument("Queued Walk requires render/raster/direction/subcell data");
    const auto render=readRenderData(readFile(argv[1]),PatchedEngineSha);
    const auto raster=readRasterData(readFile(argv[2]),PatchedEngineSha);
    const auto direction=readDirectionData(readFile(argv[3]),PatchedEngineSha);
    const auto subcells=readInfantrySubcellData(readFile(argv[4]),PatchedEngineSha);
    const auto saved=std::fegetround();std::fesetround(FE_TONEAREST);const double radians=direction.pi/-32767.;std::fesetround(saved);
    const WalkMovementNumerics n{direction,radians,[&](double v){event('Q',std::int64_t(v));return tableSqrt(render,v);},
        [&](double v){return tableSine(raster,v);},[&](double v){return tableCosine(raster,v);}};
    std::string line;std::size_t sequence=0;
    while(std::getline(std::cin,line)){
        std::istringstream in(line);char cmd=0;std::array<std::int64_t,35> v{};in>>cmd;
        for(auto& x:v)if(!(in>>x))throw std::invalid_argument("Missing queued Walk field");
        std::string extra;if(cmd!='Q'||in>>extra)throw std::invalid_argument("Queued Walk command");
        for(std::size_t i=0;i<v.size();++i){const bool word=i==21||i==22||i==23||i==26||i==27||i==28;
            if(v[i]<(word?0:std::int64_t(INT32_MIN))||v[i]>(word?std::int64_t(UINT32_MAX):std::int64_t(INT32_MAX)))throw std::invalid_argument("Queued Walk integer");}
        if(v[7]<1||v[7]>128||v[8]<0||v[8]>256||v[17]<0||v[17]>511||v[18]<0||v[18]>32||v[19]<-128||v[19]>127||v[20]<-128||v[20]>127)
            throw std::invalid_argument("Queued Walk fixture domain");
        for(auto i:{13,14,15})if(v[std::size_t(i)]<0||v[std::size_t(i)]>255)throw std::invalid_argument("Queued Walk byte");
        ActorGroundState ground{{int(v[0]),int(v[1]),int(v[2])},128,std::uint8_t(v[13])};
        Facing body{0x1234,0x2345,-1,7,256};int frozen=int(v[16]);double percentage=double(v[34]);
        std::uint8_t a1=255,a2=173,transition=197,on=std::uint8_t(v[14]),flag76=0,flag7a=0;
        WalkMovementState w{{int(v[3]),int(v[4]),int(v[5])},{},std::uint8_t(v[15]),173,197};
        std::array<std::int32_t,24> route;route[0]=int(v[6]);for(int i=1;i<24;++i)route[std::size_t(i)]=100+i;
        TerrainCellPoint cellPoint{0x5678,0x1234};std::int8_t secondary=-1;
        WalkArrivalContext arrival{{route,cellPoint,on,flag76,flag7a,secondary},{}};
        std::array<Cell,2> cells{};for(int i=0;i<2;++i){const auto j=std::size_t(21+5*i);cells[std::size_t(i)]={{std::int8_t(v[std::size_t(19+i)]),std::uint32_t(v[j+2])},std::uint32_t(v[j]),std::uint32_t(v[j+1]),int(v[j+3]),int(v[j+4])};}
        UnitDiscoveryActor mission;mission.mission98=int(v[32]);mission.queuedA0=int(v[33]);const void* target=nullptr;
        int house=int(v[31]),height=int(v[10]),level=int(v[11]),threshold=int(v[12]);
        OriginalRandomState random{0,0,103,{}};std::uint32_t seed=0x71e220;for(auto& word:random.table){seed=seed*1664525u+1013904223u;word=seed;}
        int lookups=0;const auto mutation=v[17];
        const auto mutate=[&]{
            if(mutation&1){ground.position.x=add(ground.position.x,257);ground.position.y=add(ground.position.y,-513);ground.position.z=add(ground.position.z,7);}
            if(mutation&2)ground.bridge79^=128;
            if(mutation&4)for(auto& c:cells)c.movement.level=std::bit_cast<std::int8_t>(std::uint8_t(std::uint8_t(c.movement.level)+1));
            if(mutation&8)for(auto& c:cells)c.movement.flags^=256;
            if(mutation&16)route[0]=7;if(mutation&32)on=0;
            if(mutation&64)for(auto& c:cells){c.ground^=0x1c;c.elevated^=0x1c;}
            if(mutation&128){mission.mission98=-1;mission.queuedA0=8;}
            if(mutation&256)w.destination={};
        };
        const auto tag=[&](const Coord& p){return &p==&w.head?'h':&p==&ground.position?'a':'s';};
        const auto lookup=[&](const Coord& p)->Cell&{
            const auto id=identity(p);event('N',id,tag(p),p.x,p.y,p.z);
            if(++lookups==v[18])mutate();return cells[std::size_t(id)];
        };
        WalkHeadServices hs;hs.squareRoot=n.squareRoot;hs.cell=[&](const Coord& p){return lookup(p).view();};
        hs.floor=[&](const Coord& p){event('F',tag(p),p.x,p.y,p.z);return int(v[9]);};
        hs.houseQuery=[&]{event('H',house);};hs.missionQuery=[](int m){event('M',m);};
        hs.headStore=[](int off,int value){event('L',off,std::uint32_t(value),0);};
        hs.cellStore=[&](InfantryOccupationCell c,int off,int width,std::uint32_t value){event('C',&c.ground==&cells[0].ground?0:1,off,width,value);};
        hs.cellEffect=[&](WalkHeadCell c){event('E',&c.occupation.ground==&cells[0].ground?0:1);};
        hs.randomDraw=[](std::uint32_t value,const OriginalRandomState& state){event('D',value,state.next1,state.next2);};
        WalkHeadInputs inputs{subcells,random,house,threshold,height,level};
        WalkQueuedContext q{{ground.position,mission,target},inputs,hs,transition,{}, {}};
        q.coordinateCell=[&](const Coord& p)->WalkMovementCell&{return lookup(p).movement;};
        q.admission=[&](WalkMovementCell& c,int dir,int l,int zero,int one){event('I',&c==&cells[0].movement?0:1,dir,l,zero,one);return 0;};
        WalkMovementServices services;services.trace=[](auto c,auto x,auto y,auto z){event(c,x,y,z);};services.speed=[&]{return int(v[8]);};
        services.placement.mark=[](int kind){event('K',kind);};services.placement.floor=[&](Coord p){event('F','s',p.x,p.y,p.z);return int(v[9]);};
        services.lookup=[&](TerrainCellPoint p)->WalkMovementCell&{event('B',p.x,p.y);return cells[std::size_t((p.x^p.y)&1)].movement;};
        services.currentCell=[&](Coord p)->WalkMovementCell&{return lookup(p).movement;};
        services.dirty=[&](WalkMovementCell& c){event("Dirt",&c==&cells[0].movement?0:1);};
        arrival.services.notify=[](int k){event('J',k);};arrival.services.destination=[](int a,int b){event('G',a,b);};arrival.services.resetMovement=[](){event('X');};
        const auto mode=std::array{FE_TONEAREST,FE_UPWARD,FE_DOWNWARD,FE_TOWARDZERO}[sequence++%4];std::fesetround(mode);
        for(int tick=0;tick<v[7];++tick){
            lookups=0;const auto result=processQueuedWalk(w,{ground,body,frozen,percentage,a1,a2},n,services,arrival,q,tick);
            if(std::fegetround()!=mode)throw std::logic_error("Queued Walk leaked host FP mode");
            event('R',int(result),'P',ground.position.x,ground.position.y,ground.position.z,w.destination.x,w.destination.y,w.destination.z,w.head.x,w.head.y,w.head.z,
                int(w.moving34),int(w.inProcessing35),int(w.reallyMoving36),int(ground.marked74),int(ground.bridge79),int(on),int(a2),int(transition),int(a1),std::bit_cast<std::uint64_t>(percentage),
                body.desired,body.start,body.timerStart,body.duration);
            for(auto x:route)event(x);
        }
        event('Z');for(const auto& c:cells)event(c.ground,c.elevated,c.movement.flags,c.house,c.elevatedHouse,int(c.movement.level));
        event("rng",random.next1,random.next2);for(auto word:random.table)event(word);std::cout<<'\n';std::fesetround(saved);
    }
    return 0;
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
