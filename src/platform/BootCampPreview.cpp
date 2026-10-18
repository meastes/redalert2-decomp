// SPDX-License-Identifier: GPL-3.0-or-later
#include "platform/BootCampPreview.hpp"
#include "assets/MissionDefinition.hpp"
#include "assets/StringTable.hpp"
#include "render/Renderer.hpp"
#include "sim/MissionEvent.hpp"
#include <SDL3/SDL.h>
#include <iostream>
#include <cmath>

namespace ra2 {
namespace {
void check(bool ok){if(!ok)throw std::runtime_error(SDL_GetError());}
struct Quit {~Quit(){SDL_Quit();}};
struct WindowDelete {void operator()(SDL_Window* p)const{SDL_DestroyWindow(p);}};
struct RendererDelete {void operator()(SDL_Renderer* p)const{SDL_DestroyRenderer(p);}};
struct TextureDelete {void operator()(SDL_Texture* p)const{SDL_DestroyTexture(p);}};
struct PreviewSprite {std::size_t actor;ShpImage image;Palette palette;int ready;};
// Temporary, unlit screen-space inspection. No recovered Infantry draw/sequence,
// subcell placement, depth, shadows, animation, discovery or runtime actor claim.
void sprite(Renderer& view,const PreviewSprite& sp,const MissionActorDefinition& actor,const GameAssets& assets) {
    const auto* cell=assets.cell(actor.x,actor.y);if(!cell)throw std::invalid_argument("Mission infantry outside map");
    const auto at=view.project(actor.x+.5,actor.y+.5,cell->z);const auto& image=sp.image;const auto& frame=image.frames.at(std::size_t(sp.ready));
    const auto left=int(std::lround(at.x+(frame.x-image.width/2)*view.camera.zoom));
    const auto top=int(std::lround(at.y+(frame.y-image.height/2)*view.camera.zoom));
    const int w=int(std::ceil(frame.width*view.camera.zoom)),h=int(std::ceil(frame.height*view.camera.zoom));
    for(int y=std::max(0,top);y<std::min(view.height,top+h);++y)for(int x=std::max(0,left);x<std::min(view.width,left+w);++x) {
        const int sx=std::min(frame.width-1,int((x-left)/view.camera.zoom)),sy=std::min(frame.height-1,int((y-top)/view.camera.zoom));
        const auto index=frame.pixels[std::size_t(sy)*frame.width+sx];if(!index)continue;
        const auto color=sp.palette[index];view.pixels[std::size_t(y)*view.width+x]=0xff000000u|(std::uint32_t(color.r)<<16)|(std::uint32_t(color.g)<<8)|color.b;
    }
}
void text(SDL_Renderer* target,float x,float y,const std::string& value,int columns=105) {
    std::string line;int row=0;
    for(char ch:value) {
        if(ch=='\r')continue;
        if(ch=='\n'||int(line.size())==columns){check(SDL_RenderDebugText(target,x,y+row*10,line.c_str()));line.clear();++row;if(ch=='\n')continue;}
        line+=ch;
    }
    if(!line.empty())check(SDL_RenderDebugText(target,x,y+row*10,line.c_str()));
}
}
int runBootCampPreview(const GameAssets& assets,const std::string& renderPath) {
    const Ini source(assets.store.require(assets.mapName).text());const auto mission=readMissionDefinition(source);
    const auto strings=readStringTable(assets.store.require("ra2.csf"));const Ini rules(assets.store.require("rules.ini").text()),art(assets.store.require("art.ini").text());
    Renderer view(assets,1024,720,"Gold");view.camera.zoom=2;
    auto home=assets.map.waypoints.find(mission.homeWaypoint);if(home==assets.map.waypoints.end())throw std::invalid_argument("Missing mission HomeCell waypoint");
    auto center=[&]{const auto [x,y]=home->second;const auto* cell=assets.cell(x,y);if(!cell)throw std::invalid_argument("Mission home outside map");view.center({x*256+128,y*256+128,cell->z*104});};center();
    std::vector<PreviewSprite> sprites;
    for(std::size_t i=0;i<mission.actors.size();++i) {
        const auto& actor=mission.actors[i];if(actor.kind!=MissionActorKind::Infantry||lower(actor.type)!="e1")continue;
        const auto image=rules.get(actor.type,"Image",actor.type),sequence=art.get(image,"Sequence");
        const auto ready=integers(art.get(sequence,"Ready"));if(ready.size()<3||ready[0]<0)throw std::invalid_argument("Missing infantry Ready sequence");
        auto shp=readShp(assets.store.require(image+".shp"));if(std::size_t(ready[0])>=shp.frames.size())throw std::invalid_argument("Infantry Ready frame outside image");
        const auto color=source.get(actor.house,"Color");auto palette=assets.unitPalette;
        if(!color.empty())palette=playerPalette(assets.rasterData,palette,assets.playerColors.at(lower(color)));
        sprites.push_back({i,std::move(shp),std::move(palette),ready[0]});
    }
    int selected=-1;std::string status="Select the player GI to inspect its original selection event. Movement and objectives are not available yet.";
    auto draw=[&]{view.drawMap();for(const auto& sp:sprites)sprite(view,sp,mission.actors[sp.actor],assets);};
    draw();
    std::cout<<"Boot Camp content preview: "<<assets.mapName<<"; "<<mission.triggers.size()<<" original triggers, "<<sprites.size()<<" static GI sprites. No mission actions execute.\n";
    if(!renderPath.empty()){view.writePpm(renderPath);return 0;}
    check(SDL_Init(SDL_INIT_VIDEO));Quit quit;
    std::unique_ptr<SDL_Window,WindowDelete> window(SDL_CreateWindow("Red Alert 2 - Boot Camp content preview",view.width,view.height,0));check(bool(window));
    std::unique_ptr<SDL_Renderer,RendererDelete> target(SDL_CreateRenderer(window.get(),nullptr));check(bool(target));
    std::unique_ptr<SDL_Texture,TextureDelete> texture(SDL_CreateTexture(target.get(),SDL_PIXELFORMAT_ARGB8888,SDL_TEXTUREACCESS_STREAMING,view.width,view.height));check(bool(texture));
    bool running=true;
    while(running) {
        SDL_Event event;
        while(SDL_PollEvent(&event)) {
            if(event.type==SDL_EVENT_QUIT)running=false;
            if(event.type==SDL_EVENT_KEY_DOWN)switch(event.key.key) {
                case SDLK_ESCAPE:running=false;break;
                case SDLK_LEFT:view.camera.x-=40;break;case SDLK_RIGHT:view.camera.x+=40;break;
                case SDLK_UP:view.camera.y-=40;break;case SDLK_DOWN:view.camera.y+=40;break;
                case SDLK_H:center();break;default:break;
            }
            if(event.type==SDL_EVENT_MOUSE_WHEEL)view.camera.zoom=std::clamp(view.camera.zoom+event.wheel.y*.25,0.5,3.0);
            if(event.type==SDL_EVENT_MOUSE_BUTTON_DOWN&&event.button.button==SDL_BUTTON_RIGHT)status="Infantry walking is the next integration dependency; this preview issues no move or objective command.";
            if(event.type==SDL_EVENT_MOUSE_BUTTON_DOWN&&event.button.button==SDL_BUTTON_LEFT) {
                selected=-1;
                for(const auto& sp:sprites) {
                    const auto& actor=mission.actors[sp.actor];if(lower(actor.house)!=lower(mission.player))continue;
                    const auto* cell=assets.cell(actor.x,actor.y);const auto p=view.project(actor.x+.5,actor.y+.5,cell->z);
                    if(std::abs(p.x-event.button.x)>14*view.camera.zoom||std::abs(p.y-event.button.y)>18*view.camera.zoom)continue;
                    selected=int(sp.actor);status="Selected "+localizedText(strings,rules.get(actor.type,"UIName"))+". ";
                    if(!mission.tags.contains(actor.tag)){status+="No mission tag.";break;}
                    const auto& trigger=mission.triggers.at(mission.tags.at(actor.tag).trigger);
                    for(const auto& definition:trigger.events)if(definition.kind==33) {
                        const auto result=missionEventOccurred(33,std::stoi(definition.argument),33,0,0,nullptr,{[](auto){}});
                        status+="Selection event "+std::to_string(definition.kind)+(result?" eligible: ":" false: ")+trigger.name+". Actions are pending recovery.";
                    }
                    std::cout<<status<<'\n'<<std::flush;break;
                }
                if(selected<0)status="Select the player GI. Arrows pan, wheel zooms, H returns home, Esc closes.";
            }
        }
        draw();check(SDL_UpdateTexture(texture.get(),nullptr,view.pixels.data(),view.width*4));check(SDL_RenderTexture(target.get(),texture.get(),nullptr,nullptr));
        // Building/UI stand-ins are not actors, discovery producers or actions.
        check(SDL_SetRenderDrawColor(target.get(),80,150,210,255));
        for(const auto& actor:mission.actors)if(actor.kind==MissionActorKind::Structure) {
            const auto* cell=assets.cell(actor.x,actor.y);if(!cell)continue;
            const auto p=view.project(actor.x+.5,actor.y+.5,cell->z);SDL_FRect box{float(p.x-10),float(p.y-7),20,14};
            check(SDL_RenderRect(target.get(),&box));if(p.x>0&&p.x<view.width-60&&p.y>100&&p.y<view.height-110)text(target.get(),float(p.x+12),float(p.y),actor.type);
        }
        if(selected>=0) {
            const auto& actor=mission.actors[std::size_t(selected)];const auto p=view.project(actor.x+.5,actor.y+.5,assets.cell(actor.x,actor.y)->z);
            check(SDL_SetRenderDrawColor(target.get(),100,255,100,255));SDL_FRect box{float(p.x-18),float(p.y-32),36,44};check(SDL_RenderRect(target.get(),&box));
        }
        check(SDL_SetRenderDrawColor(target.get(),12,18,24,255));SDL_FRect top{0,0,1024,92},bottom{0,642,1024,78};check(SDL_RenderFillRect(target.get(),&top));check(SDL_RenderFillRect(target.get(),&bottom));
        check(SDL_SetRenderDrawColor(target.get(),235,240,245,255));text(target.get(),12,10,"BOOT CAMP CONTENT PREVIEW - tutorial movement and objectives are not available yet");
        text(target.get(),12,28,localizedText(strings,mission.briefing));text(target.get(),12,650,status);
        text(target.get(),12,686,"Static GI frames and building markers; approximate placement/palette/layering. No fog, audio or mission actions.");
        check(SDL_RenderPresent(target.get()));SDL_Delay(16);
    }
    return 0;
}
}
