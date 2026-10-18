// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "platform/OwnedTerrainRuntime.hpp"
#include "platform/FramePacer.hpp"
#include <SDL3/SDL.h>
#include <fstream>
#include <iostream>
namespace ra2 {
struct OwnedSdlOptions {
    int speed=3,detail=2;
    std::string playerColor="DarkRed",render;
    bool smoke=false;
    std::filesystem::path output;
};
inline int runOwnedSdl(GameAssets& assets,const OwnedSdlOptions& options){
    constexpr int width=1024,height=720;
    // Explicit bounded runtime policy; low-level construction defaults remain guarded.
    const auto makeRuntime=[&]{return ownedTerrainRuntime(assets,OwnedUnitAdvancePolicy::ordinaryAdmission);};
    auto runtime=makeRuntime();
    Renderer view(assets,width,height,options.playerColor,options.detail);
    view.camera.zoom=2;view.center(runtime->world().actor(0).state.movement.actor.position);
    const auto withScene=[&](auto&& f){
        auto& world=runtime->world();const auto& c=world.context();OwnedUnitDrawingMap map(*c.map,*c.unit);
        const std::array<OwnedUnitDrawActor,2> actors{{{0,world.actor(0).state,world.actor(0).turret,&world.movementTargetStorage(0)},{1,world.actor(1).state,world.actor(1).turret,&world.movementTargetStorage(1)}}};
        OwnedUnitDrawScene scene{map,actors,runtime->selected()};return f(scene);
    };
    const auto draw=[&]{withScene([&](auto& scene){view.drawOwned(OwnedUnitDrawFrame{runtime->tick()},scene);});};
    if(!options.render.empty()){draw();view.writePpm(options.render);return 0;}
    const auto check=[](bool value){if(!value)throw std::runtime_error(SDL_GetError());};
    const auto require=[](bool value,const char* message){if(!value)throw std::runtime_error(message);};
    check(SDL_Init(SDL_INIT_VIDEO));struct Quit{~Quit(){SDL_Quit();}} quit;
    std::unique_ptr<SDL_Window,decltype(&SDL_DestroyWindow)> window(SDL_CreateWindow(
        "Red Alert 2 Native | two owned Rhinos",width,height,SDL_WINDOW_RESIZABLE|(options.smoke?SDL_WINDOW_HIDDEN:0)),SDL_DestroyWindow);check(bool(window));
    std::unique_ptr<SDL_Renderer,decltype(&SDL_DestroyRenderer)> renderer(SDL_CreateRenderer(window.get(),nullptr),SDL_DestroyRenderer);check(bool(renderer));
    check(SDL_SetRenderLogicalPresentation(renderer.get(),width,height,SDL_LOGICAL_PRESENTATION_LETTERBOX));
    std::unique_ptr<SDL_Texture,decltype(&SDL_DestroyTexture)> texture(SDL_CreateTexture(renderer.get(),SDL_PIXELFORMAT_ARGB8888,SDL_TEXTUREACCESS_STREAMING,width,height),SDL_DestroyTexture);check(bool(texture));
    check(SDL_SetTextureScaleMode(texture.get(),SDL_SCALEMODE_NEAREST));
    FramePacer pacer(options.speed);std::size_t scenery=0,prop=0;
    bool running=true;auto last=SDL_GetTicksNS();Uint64 lastRender=0;int frame=0;
    // Scripted checks inject real SDL events into this same loop. They are native
    // integration evidence, not observations of the original UI or frame loop.
    struct Action{std::string label;std::function<void()> inject,verify;bool advance=false;};
    std::vector<Action> actions;
    const auto key=[&](SDL_Keycode code){SDL_Event e{};e.type=SDL_EVENT_KEY_DOWN;e.key.key=code;check(SDL_PushEvent(&e));};
    const auto click=[&](Coord p,Uint8 button){const auto at=view.project(p.x/256.0,p.y/256.0,p.z/104.0);
        SDL_Event e{};e.type=SDL_EVENT_MOUSE_BUTTON_DOWN;e.button.button=button;e.button.x=float(at.x);e.button.y=float(at.y);check(SDL_PushEvent(&e));};
    const auto position=[&](int id){return runtime->world().actor(id).state.movement.actor.position;};
    const auto target=[&](int x,int y){TerrainMapView map(assets.preparedTerrain);auto at=cellCenter(x,y);at.z=map.floor(at);return at;};
    const auto selected=[&](int id){return [&,id]{require(runtime->selected()==id,"SDL selected the wrong owned actor");};};
    const auto add=[&](std::string label,std::function<void()> inject={},std::function<void()> verify={},bool advance=false){actions.push_back({std::move(label),std::move(inject),std::move(verify),advance});};
    const auto wait=[&](int n){for(int i=0;i<n;++i)add("advance",{},{},true);};
    std::uint16_t wantedBody=0,wantedTurret=0;Coord stopped{},initial0{},initial1{};
    int pauseTick=0,curveSeven=0;bool curveChecking=false;std::array<Coord,2> sevenPositions{};std::ofstream trace;
    if(options.smoke){
        std::filesystem::create_directories(options.output);trace.open(options.output/"native-sdl.jsonl");require(bool(trace),"Cannot open SDL trace");
        initial0=position(0);initial1=position(1);
        add("select1",[&]{click(position(1),SDL_BUTTON_LEFT);},selected(1));
        add("turn1",[&]{key(SDLK_Q);key(SDLK_D);},[&]{auto& w=runtime->world();
            require(w.actor(1).state.movement.body.desired==8192&&w.actor(1).turret.desired==40960&&w.actor(0).state.movement.body.desired==16384&&w.actor(0).turret.desired==16384,"SDL actor1 turns aliased actor0");});
        wait(40);
        add("reset",[&]{key(SDLK_R);},[&]{require(runtime->tick()==0&&runtime->selected()==-1&&position(0)==initial0&&position(1)==initial1,"SDL reset kept old world");});
        add("unselected",[&]{for(auto k:{SDLK_G,SDLK_Q,SDLK_E,SDLK_A,SDLK_D,SDLK_S})key(k);click(target(88,101),SDL_BUTTON_RIGHT);},[&]{require(!runtime->moving(0)&&!runtime->moving(1)&&position(0)==initial0,"Unselected SDL commands moved a Unit");});
        add("select0",[&]{click(position(0),SDL_BUTTON_LEFT);},selected(0));
        add("occupied-refusal",[&]{click(position(1),SDL_BUTTON_RIGHT);},[&]{require(!runtime->moving(0)&&position(0)==initial0&&runtime->status!="DIRECT ROUTE ACCEPTED","SDL occupied target accepted");});
        add("move0",[&]{key(SDLK_G);},[&]{require(runtime->moving(0)&&!runtime->moving(1)&&position(0)==initial0,"SDL move0 failed/committed preview state");});
        add("select1",[&]{click(position(1),SDL_BUTTON_LEFT);},selected(1));
        add("future-refusal",[&]{click(target(88,101),SDL_BUTTON_RIGHT);},[&]{require(!runtime->moving(1)&&runtime->moving(0)&&position(1)==initial1,"SDL future occupied order accepted");});
        add("move1",[&]{click(target(92,101),SDL_BUTTON_RIGHT);},[&]{require(runtime->moving(0)&&runtime->moving(1)&&position(1)==initial1,"SDL move1 failed/advanced preview");});
        wait(3);
        add("both-moving",{},[&]{require(runtime->world().actor(0).state.movement.driving&&runtime->world().actor(1).state.movement.driving&&position(0)!=initial0&&position(1)!=initial1,"Both SDL actors did not move concurrently");});
        add("select0",[&]{click(position(0),SDL_BUTTON_LEFT);},selected(0));
        add("deferred-body",[&]{auto a=runtime->world().actor(0);wantedBody=std::uint16_t(a.state.movement.body.desired+8192);wantedTurret=std::uint16_t(a.turret.desired-8192);key(SDLK_E);key(SDLK_A);},[&]{require(runtime->world().actor(0).commands.pendingBodyTurn.has_value(),"SDL moving body turn was not deferred");});
        add("select1",[&]{click(position(1),SDL_BUTTON_LEFT);},selected(1));
        add("stop1",[&]{stopped=position(1);key(SDLK_S);},[&]{require(runtime->world().actor(1).state.movement.driving&&runtime->world().actor(1).state.route.front()==-1&&!runtime->world().actor(1).commands.navigationTarget,"SDL stop discarded committed track");});
        wait(160);
        add("settled",{},[&]{auto& w=runtime->world();require(!runtime->moving(0)&&!runtime->moving(1)&&!w.actor(0).commands.pendingBodyTurn&&w.actor(0).state.movement.body.current(runtime->tick())==wantedBody&&w.actor(0).turret.current(runtime->tick())==wantedTurret&&position(1)!=stopped&&position(1).x<cellCenter(92,101).x,"SDL stop/deferred turns did not settle independently");});
        add("pause",[&]{pauseTick=runtime->tick();key(SDLK_SPACE);},{},true);wait(2);
        add("paused",{},[&]{require(runtime->paused&&runtime->tick()==pauseTick,"SDL pause advanced time");});
        add("resume",[&]{key(SDLK_SPACE);},{},true);
        add("resumed",{},[&]{require(!runtime->paused&&runtime->tick()==pauseTick+1,"SDL resume lost scheduler tick");});
        add("reset",[&]{key(SDLK_R);});
        add("select1",[&]{click(position(1),SDL_BUTTON_LEFT);},selected(1));
        add("replace1",[&]{click(target(91,101),SDL_BUTTON_RIGHT);});
        add("append1",[&]{SDL_SetModState(SDL_KMOD_CTRL);click(target(92,101),SDL_BUTTON_RIGHT);},[&]{auto a=runtime->world().actor(1);require(a.state.route[0]==2&&a.state.route[1]==2&&a.state.destination.x==cellCenter(92,101).x,"SDL append lost actor1 queue");});
        wait(240);
        add("arrived1",{},[&]{require(!runtime->moving(1)&&position(1).x==cellCenter(92,101).x&&position(0)==initial0,"SDL actor1 waypoint arrival failed");});
        add("replace1",[&]{click(target(91,101),SDL_BUTTON_RIGHT);});
        add("retarget1",[&]{click(target(93,101),SDL_BUTTON_RIGHT);},[&]{require(runtime->world().actor(1).state.destination.x==cellCenter(93,101).x,"SDL replacement retained old target");});
        wait(240);
        add("retarget-arrived1",{},[&]{require(!runtime->moving(1)&&position(1).x==cellCenter(93,101).x&&position(0)==initial0,"SDL retarget arrival failed");});
        add("aim1",[&]{SDL_SetModState(SDL_KMOD_SHIFT);click(target(93,103),SDL_BUTTON_RIGHT);},[&]{require(runtime->world().actor(1).commands.manualTurret&&!runtime->moving(1)&&!runtime->world().actor(0).commands.manualTurret,"SDL manual aim selected wrong actor");});
        wait(40);
        add("final-reset",[&]{key(SDLK_R);},[&]{require(runtime->tick()==0&&position(0)==initial0&&position(1)==initial1,"Final SDL reset failed");});
        // Reach the curve from ordinary input: no seeded Drive/head/index or
        // actor/Cell-list edits. These routes/timings remain supplied policies.
        const auto setupMove=[&](int id,int x,int y,int ticks){
            add("curve-select"+std::to_string(id),[&,id]{click(position(id),SDL_BUTTON_LEFT);},selected(id));
            add("curve-setup-move",[&,id,x,y]{stopped=position(id);click(target(x,y),SDL_BUTTON_RIGHT);},[&,id,x,y]{
                require(runtime->status=="DIRECT ROUTE ACCEPTED"&&position(id)==stopped&&runtime->world().actor(id).commands.navigationTarget==target(x,y),"SDL curve setup command refused/advanced preview");});
            wait(ticks);
            add("curve-setup-arrival",{},[&,id,x,y]{require(!runtime->moving(id)&&position(id)==target(x,y),"SDL curve setup arrival failed");});
        };
        setupMove(1,94,101,110);setupMove(0,91,101,137);setupMove(0,91,102,41);
        setupMove(1,93,101,54);setupMove(1,93,105,122);setupMove(1,94,105,41);
        add("curve-body0",[&]{click(position(0),SDL_BUTTON_LEFT);key(SDLK_Q);key(SDLK_Q);},selected(0));
        add("curve-body1",[&]{click(position(1),SDL_BUTTON_LEFT);key(SDLK_Q);key(SDLK_Q);key(SDLK_Q);},selected(1));
        wait(80);
        add("curve-ready",[&]{key(SDLK_H);},[&]{require(runtime->tick()==585&&runtime->world().actor(0).state.movement.body.current(585)==16384&&runtime->world().actor(1).state.movement.body.current(585)==57344,"SDL curve body preparation failed");});
        add("curve-order0",[&]{curveChecking=true;click(position(0),SDL_BUTTON_LEFT);click(target(92,102),SDL_BUTTON_RIGHT);},[&]{require(runtime->selected()==0&&runtime->status=="DIRECT ROUTE ACCEPTED","SDL curve first order refused");});
        add("curve-waypoint0",[&]{SDL_SetModState(SDL_KMOD_CTRL);click(target(93,103),SDL_BUTTON_RIGHT);},[&]{require(runtime->status=="WAYPOINT APPENDED","SDL curve diagonal waypoint refused");});
        add("curve-tail0",[&]{SDL_SetModState(SDL_KMOD_CTRL);click(target(93,105),SDL_BUTTON_RIGHT);},[&]{auto a=runtime->world().actor(0);
            require(runtime->status=="WAYPOINT APPENDED"&&a.state.route[0]==2&&a.state.route[1]==3&&a.state.route[2]==4&&a.state.route[3]==4&&runtime->tick()==585,"SDL curve tail/command-only acceptance failed");});
        wait(14);
        add("curve-order1",[&]{click(position(1),SDL_BUTTON_LEFT);click(target(92,103),SDL_BUTTON_RIGHT);},[&]{require(runtime->selected()==1&&runtime->status=="DIRECT ROUTE ACCEPTED","SDL curve resident order refused");});
        wait(31);
        add("curve-result7",{},[&]{require(curveSeven==1&&runtime->tick()==630,"SDL never reached actual moving-resident Advance7");});
        wait(160);
        add("curve-arrived",{},[&]{require(!runtime->moving(0)&&!runtime->moving(1)&&position(0)==target(93,105)&&position(1)==target(92,103)&&position(0)!=sevenPositions[0]&&position(1)!=sevenPositions[1],"SDL result7 lost later independent movement/arrival");});
        add("curve-reset",[&]{key(SDLK_R);},[&]{require(runtime->tick()==0&&runtime->selected()==-1&&position(0)==initial0&&position(1)==initial1,"SDL curve reset kept state");});
    }
    while(running){
        Action* action=options.smoke?&actions.at(std::size_t(frame)):nullptr;
        if(action&&action->inject)action->inject();
        SDL_Event e{};while(SDL_PollEvent(&e)){
            check(SDL_ConvertEventToRenderCoordinates(renderer.get(),&e));
            if(e.type==SDL_EVENT_QUIT)running=false;
            else if(e.type==SDL_EVENT_MOUSE_BUTTON_DOWN){
                if(e.button.button==SDL_BUTTON_LEFT)runtime->select(withScene([&](auto& scene){return view.hitOwnedActor(scene,e.button.x,e.button.y);}));
                else if(e.button.button==SDL_BUTTON_RIGHT&&runtime->selected()>=0){
                    const auto picked=terrainPick(assets,view,e.button.x,e.button.y);
                    if(!picked){runtime->status="NO PREPARED CELL AT CURSOR";continue;}
                    const int x=int(picked->x),y=int(picked->y);
                    if(SDL_GetModState()&SDL_KMOD_SHIFT)runtime->aim(cellCenter(x,y),*assets.driveData);
                    else (void)runtime->move(x,y,(SDL_GetModState()&SDL_KMOD_CTRL)!=0);
                }
            }else if(e.type==SDL_EVENT_MOUSE_WHEEL)view.camera.zoom=std::clamp(view.camera.zoom*std::pow(1.15,e.wheel.y),.5,4.);
            else if(e.type==SDL_EVENT_KEY_DOWN&&!e.key.repeat){
                const auto k=e.key.key;
                if(k==SDLK_ESCAPE)running=false;
                else if(k==SDLK_R){runtime=makeRuntime();pacer.reset();view.center(position(0));}
                else if(k==SDLK_SPACE)runtime->paused=!runtime->paused;
                else if(k==SDLK_LEFTBRACKET)pacer.setSpeed(std::max(0,pacer.speed()-1));
                else if(k==SDLK_RIGHTBRACKET)pacer.setSpeed(std::min(6,pacer.speed()+1));
                else if(k==SDLK_H)view.center(position(runtime->selected()<0?0:runtime->selected()));
                else if(k==SDLK_T)view.centerScenery(scenery++);
                else if(k==SDLK_P)view.centerProp(prop++);
                else if(k==SDLK_EQUALS||k==SDLK_PLUS)view.camera.zoom=std::min(4.,view.camera.zoom*1.15);
                else if(k==SDLK_MINUS)view.camera.zoom=std::max(.5,view.camera.zoom/1.15);
                else if(k==SDLK_C){auto it=assets.playerColors.find(view.playerColor());if(++it==assets.playerColors.end())it=assets.playerColors.begin();view.setPlayerColor(it->first);}
                else if(k==SDLK_S)runtime->stop();
                else if(k==SDLK_Q||k==SDLK_E)runtime->turnBody(k==SDLK_Q?-8192:8192);
                else if(k==SDLK_A||k==SDLK_D)runtime->turnTurret(k==SDLK_A?-8192:8192);
                else if(k==SDLK_G&&runtime->selected()>=0){const auto at=position(runtime->selected());(void)runtime->move(at.x/256+2,at.y/256);}
            }
        }
        if(action&&action->verify)action->verify();
        if(options.smoke)SDL_SetModState(SDL_KMOD_NONE);
        const auto now=SDL_GetTicksNS();const double elapsed=std::min(.1,double(now-last)/1e9);last=now;
        const auto* keys=SDL_GetKeyboardState(nullptr);const double pan=360*elapsed/view.camera.zoom;
        view.camera.x+=(keys[SDL_SCANCODE_RIGHT]-keys[SDL_SCANCODE_LEFT])*pan;view.camera.y+=(keys[SDL_SCANCODE_DOWN]-keys[SDL_SCANCODE_UP])*pan;
        const auto milliseconds=options.smoke?std::uint32_t(frame*96):std::uint32_t(now/1000000);pacer.pause(runtime->paused);
        const bool advanced=pacer.ready(milliseconds)&&(!action||action->advance);
        if(advanced){
            pacer.begin(milliseconds);
            if(!options.smoke)runtime->step();
            else{
                auto calls=OwnedTerrainRuntime::calls(runtime->world());
                for(int id:{0,1})calls[std::size_t(id)].decision=[&,id](char kind,int result){
                    if(kind!='D'||result!=7||!curveChecking)return;
                    // Read actual consumer-time membership without map/floor
                    // queries or warming fallback/lazy state for telemetry.
                    auto& w=runtime->world();const auto& c=w.context();auto a=w.actor(id);
                    require(a.state.route[0]>=0&&a.state.route[0]<=7,"SDL result7 missing queued target");
                    const auto [dx,dy]=directionOffset(a.state.route[0]);
                    const int x=a.state.movement.head.x/256+dx,y=a.state.movement.head.y/256+dy;
                    require(x>=0&&x<512&&y>=0&&y<512,"SDL result7 target outside map");
                    const int slot=c.map->slots[std::size_t(y)*512+std::size_t(x)];require(slot>=0,"SDL result7 target was fallback");
                    bool resident=false;int count=0;
                    for(int member=c.unit->cellMembership(std::size_t(slot)).head;member!=-1;member=c.unit->membership.actors.at(member).next){
                        require(member>=0&&member<2&&++count<=2,"SDL result7 target list unbound/cyclic");
                        const auto p=position(member);require(p.x/256==x&&p.y/256==y,"SDL result7 resident location/list mismatch");
                        resident|=member==1-id;
                    }
                    require(id==0&&x==93&&y==104&&resident&&w.actor(0).state.movement.driving&&w.actor(1).state.movement.driving,"SDL result7 missing genuine moving target resident");
                    ++curveSeven;sevenPositions={position(0),position(1)};
                    trace<<"{\"event\":\"actual-Advance7\",\"tick\":"<<runtime->tick()<<",\"actor\":"<<id<<",\"targetX\":"<<x<<",\"targetY\":"<<y<<",\"resident\":"<<1-id<<"}\n";
                };
                runtime->step(calls);
            }
        }
        if(advanced||action||frame==0||now-lastRender>=16000000){
            lastRender=now;draw();
            if(action){
                auto& w=runtime->world();const auto& c=w.context();std::array<int,2> counts{};
                for(const auto& [id,cell]:c.unit->membership.cells){(void)id;int n=0;for(int a=cell.head;a!=-1;a=c.unit->membership.actors.at(a).next){require(a>=0&&a<2&&++n<=2,"SDL list unbound/cyclic");++counts[std::size_t(a)];}}
                require(counts==std::array<int,2>{1,1}&&!c.admission,"SDL shared membership missing/duplicated or legacy admission enabled");
                require(view.ownedDraws.size()==2&&view.registeredUnits().size()==2&&view.registeredUnits()[0].actor==0&&view.registeredUnits()[1].actor==1,"SDL draw lost distinct resources/registry");
                for(int id:{0,1}){const auto& d=view.ownedDraws[std::size_t(id)];auto a=w.actor(id);require(d.id==id&&d.location==position(id)&&d.body==a.state.movement.body.current(runtime->tick())&&d.turret==a.turret.current(runtime->tick()),"SDL draw used another actor's pose");}
                trace<<"{\"frame\":"<<frame<<",\"tick\":"<<runtime->tick()<<",\"label\":\""<<action->label<<"\",\"selected\":"<<runtime->selected()<<",\"x0\":"<<position(0).x<<",\"x1\":"<<position(1).x<<",\"draws\":"<<view.ownedDraws.size()<<"}\n";
                if(action->label!="advance")view.writePpm(options.output/(std::to_string(frame)+"-"+action->label+".ppm"));
            }
            check(SDL_UpdateTexture(texture.get(),nullptr,view.pixels.data(),width*4));check(SDL_RenderClear(renderer.get()));check(SDL_RenderTexture(renderer.get(),texture.get(),nullptr,nullptr));
            check(SDL_SetRenderDrawColor(renderer.get(),14,19,23,255));SDL_FRect top{0,0,width,69},bottom{0,height-46,width,46};check(SDL_RenderFillRect(renderer.get(),&top));check(SDL_RenderFillRect(renderer.get(),&bottom));
            check(SDL_SetRenderDrawColor(renderer.get(),226,233,228,255));
            check(SDL_RenderDebugText(renderer.get(),14,12,"RED ALERT 2 NATIVE / TWO OWNED RHINOS / BOUNDED MOVEMENT PROTOTYPE"));
            check(SDL_RenderDebugText(renderer.get(),14,29,"Select either tank | Direct routes, sampled clearance, picking, camera and scheduling are supplied policies"));
            check(SDL_RenderDebugText(renderer.get(),14,46,"LMB select | RMB move | Ctrl-RMB waypoint | Shift-RMB aim | Q/E body | A/D turret | S stop | G +2 cells"));
            check(SDL_RenderDebugText(renderer.get(),14,height-34,runtime->status.c_str()));
            const auto info="tick "+std::to_string(runtime->tick())+" | selected "+std::to_string(runtime->selected())+" | Space pause | R reset | H center | Arrows pan | +/- zoom";
            check(SDL_RenderDebugText(renderer.get(),14,height-17,info.c_str()));check(SDL_RenderPresent(renderer.get()));
        }
        ++frame;
        if(options.smoke&&std::size_t(frame)==actions.size()){
            require(curveSeven==1,"SDL result7 acceptance missing");
            require(view.voxelHits>0&&view.shadowHits>0,"SDL shared warm caches never reused");
            std::cout<<"Owned SDL: "<<frame<<" frames; both selected actors, concurrent movement, stop/deferred body/turret, occupied/future refusal, append/replacement/aim, pause/reset, shared membership/drawing, actual Advance7 curve and later arrival: PASS (native integration only)\n";return 0;
        }
        if(!options.smoke)SDL_Delay(std::min(8u,std::max(1u,pacer.sleepHint(milliseconds))));
    }
    if(options.smoke)throw std::runtime_error("Owned SDL acceptance interrupted before completion");
    return 0;
}
}
