// SPDX-License-Identifier: GPL-3.0-or-later
#include "platform/OwnedTerrainRuntime.hpp"
#include "owned_world_snapshot.hpp"
#include <iostream>
using namespace ra2;
namespace {
void require(bool value,const char* why){if(!value)throw std::runtime_error(why);}
void draw(Renderer& view,OwnedTerrainRuntime& rt){
    auto& w=rt.world();const auto& c=w.context();OwnedUnitDrawingMap map(*c.map,*c.unit);
    const std::array<OwnedUnitDrawActor,2> actors{{{0,w.actor(0).state,w.actor(0).turret},{1,w.actor(1).state,w.actor(1).turret}}};
    OwnedUnitDrawScene scene{map,actors,rt.selected()};view.drawOwned(OwnedUnitDrawFrame{rt.tick()},scene);
    require(view.ownedDraws.size()==2,"Scatter drawing lost an actor");
    for(int i:{0,1})require(view.ownedDraws[i].id==i&&view.ownedDraws[i].location==w.actor(i).state.movement.actor.position,
        "Scatter drawing inferred another actor position");
}
}
int main(int argc,char** argv){try{
    if(argc!=2)return 2;
    GameAssets assets(argv[1],"mp03t4.map");prepareTerrainAssets(assets);prepareStaticScenery(assets);
    auto rt=ownedTerrainRuntime(assets,OwnedUnitAdvancePolicy::ordinaryScatter);
    auto& w=rt->world();require(w.hasScatter(),"Missing explicit Scatter policy");
    Renderer view(assets,1024,720);view.camera.zoom=2;view.center(w.actor(0).state.movement.actor.position);
    const auto order=[&](int id,int x,int y,bool append=false){
        rt->select(id);const auto at=w.actor(id).state.movement.actor.position;const int tick=rt->tick();
        const auto result=rt->move(x,y,append);
        require(result&&result->status==OwnedUnitMoveStatus::accepted&&result->ticks==0&&
            rt->tick()==tick&&w.actor(id).state.movement.actor.position==at,"Scatter scenario command refused or predicted movement");
    };
    const auto settle=[&](int id){int n=0;while(rt->moving(id)&&++n<=1024){rt->step();if(n%8==0)draw(view,*rt);}
        require(n<=1024&&!rt->moving(id),"Scatter setup failed to arrive");};
    order(1,94,101);settle(1);order(0,91,101);settle(0);order(0,91,102);settle(0);
    order(1,93,104);settle(1);rt->select(0);rt->turnBody(-16384);
    for(int n=0;n<80;++n)rt->step();
    require(w.actor(0).state.movement.body.current(rt->tick())==16384,"Scatter scenario body preparation failed");
    const auto resident=w.actor(1).state.movement.actor.position;
    Coord recoveredDestination{};
    order(0,92,102);order(0,92,103,true);order(0,93,104,true);
    require(w.actor(0).state.route[0]==2&&w.actor(0).state.route[1]==4&&w.actor(0).state.route[2]==3&&
        w.actor(0).state.route[3]==-1,"Scatter scenario lost supplied curve");
    int six=0,dispatch=0,clones=0;
    auto calls=OwnedTerrainRuntime::calls(w);
    calls[0].decision=[&](char kind,int value){if(kind=='D'&&value==6)++six;};
    calls[0].scatter=[&](char group,char kind,auto actor,auto,auto){if(group=='c'&&kind=='S'){
        require(actor==0,"Curve dispatched an actor outside its actual head Cell");++dispatch;}};
    for(int n=0;n<512&&(rt->moving(0)||rt->moving(1));++n){
        rt->step(calls,[&](int actor,bool){
            if(actor!=0||!w.pendingScatterRoute(0))return;
            const auto* target=w.movementTarget(0);require(target,"Scatter route has no Cell target");
            recoveredDestination=w.actor(0).state.destination;
            const auto snapshot=owned_check::snapshot(w);
            auto copy=w.clone();const auto* rebound=copy->movementTarget(0);
            require(rebound&&rebound!=target&&rebound->position==target->position&&
                rebound==copy->context().map->table[std::size_t(rebound->position.y)*512+std::size_t(rebound->position.x)],
                "Scatter clone retained source target identity");
            OwnedUnitOrders(*copy,assets.driveData->stopScale).followScatter(0);
            const auto bound=OwnedTerrainRuntime::calls(*copy);
            copy->process(0,assets.speed,rt->tick(),0,bound[0]);
            require(owned_check::snapshot(w)==snapshot&&w.movementTarget(0)==target&&w.pendingScatterRoute(0)==target,
                "Discarded Scatter clone changed live owners or targets");++clones;
        });
        if(n%8==0)draw(view,*rt);
    }
    if(!six||!dispatch||!clones)std::cerr<<"encounter counts "<<six<<' '<<dispatch<<' '<<clones<<" at "
        <<w.actor(0).state.movement.actor.position.x<<','<<w.actor(0).state.movement.actor.position.y<<" resident "
        <<w.actor(1).state.movement.actor.position.x<<','<<w.actor(1).state.movement.actor.position.y<<'\n';
    require(six&&dispatch&&clones,"No actual native Advance6/Cell Scatter/target clone encountered");
    require(six==1&&dispatch==1&&clones==1,"Queue consumption spuriously requested a new Scatter route");
    require(!rt->moving(0)&&!rt->moving(1)&&w.actor(0).state.movement.actor.position==recoveredDestination&&
        w.actor(1).state.movement.actor.position==resident,"Self-Scatter failed to arrive or displaced the stationary blocker");
    require(!w.movementTarget(0)&&!w.movementTarget(1),"Arrived Scatter retained its original target");
    const auto moved=w.actor(1).state.movement.actor.position;
    order(1,94,104);settle(1);
    require(w.actor(1).state.movement.actor.position!=moved&&w.actor(0).state.movement.actor.position==recoveredDestination,
        "Scatter actors lost independent commands");
    draw(view,*rt);const auto pixels=view.pixels;draw(view,*rt);require(view.pixels==pixels,"Scatter warm draw changed pixels");
    std::cout<<"Owned self-Scatter: "<<six<<" Advance6, "<<dispatch<<" actual member dispatches, "<<clones
        <<" discarded target-rebound clones; mover arrival, unchanged blocker, later independent command, warm drawing PASS"
        <<" (native diagnostic integration; no original interaction or SDL displacement proof)\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
