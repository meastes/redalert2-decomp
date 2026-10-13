// SPDX-License-Identifier: GPL-3.0-or-later
#include "render/Renderer.hpp"
#include <algorithm>
#include <cmath>
#include <fstream>
#include <numeric>

namespace ra2 {
Renderer::Renderer(const GameAssets& assets,int w,int h,const std::string& playerColor):assets_(assets),width(w),height(h),pixels(std::size_t(w)*h) {
    if(w<=0||h<=0||w>4096||h>4096) throw std::runtime_error("Invalid framebuffer size");
    if(!std::isfinite(assets.map.ambient)||!std::isfinite(assets.map.level))throw std::runtime_error("Invalid map lighting");
    for(auto tint:assets.map.tint)if(!std::isfinite(tint))throw std::runtime_error("Invalid map tint");
    heightScale_=worldHeightScale(assets.rasterData,assets.renderData);
    std::array<int,3> tint{};for(int i=0;i<3;++i)tint[i]=int(std::clamp(assets.map.tint[i],0.0,2.0)*1000);
    std::array<std::uint8_t,256> affected;affected.fill(1);
    terrainPalettes_=lightPalette(assets.renderData,assets.terrainPalette,tint,53,affected);
    setPlayerColor(playerColor);
}
void Renderer::setPlayerColor(const std::string& name) {
    const auto color=lower(name);const auto it=assets_.playerColors.find(color);
    if(it==assets_.playerColors.end())throw std::invalid_argument("Unknown rules player color: "+name);
    std::array<int,3> tint{};for(int i=0;i<3;++i)tint[i]=int(std::clamp(assets_.map.tint[i],0.0,2.0)*1000);
    std::array<std::uint8_t,256> affected;affected.fill(1);
    unitPalettes_=lightPalette(assets_.renderData,playerPalette(assets_.rasterData,assets_.unitPalette,it->second),tint,53,affected);
    playerColor_=color;
}
PixelPoint Renderer::viewportOrigin() const {
    const int w=int(std::ceil(width/camera.zoom)),h=int(std::ceil(height/camera.zoom));
    return {int(std::lround(camera.x))-w/2,int(std::lround(camera.y))-h/2};
}
Point Renderer::project(double x,double y,double z) const {
    const auto p=worldPixels(heightScale_,{int(std::llround(x*256)),int(std::llround(y*256)),int(std::llround(z*104))});
    const auto origin=viewportOrigin();return {(p.x-origin.x)*camera.zoom,(p.y-origin.y)*camera.zoom};
}
Position Renderer::unproject(double x,double y,double z) const {
    const auto origin=viewportOrigin();const double a=(x/camera.zoom+origin.x)/30;
    const double b=(y/camera.zoom+origin.y+heightPixels(heightScale_,int(std::llround(z*104))))/15;
    return {(a+b)/2,(b-a)/2}; // input/camera adapter, original tactical inverse not yet recovered
}
void Renderer::center(const Simulation& sim) {
    const auto p=worldPixels(heightScale_,{sim.drive.position.x,sim.drive.position.y,sim.elevation*104});camera.x=p.x;camera.y=p.y;
}
void Renderer::terrain() {
    renderWidth_=int(std::ceil(width/camera.zoom));renderHeight_=int(std::ceil(height/camera.zoom));
    if(renderWidth_<1||renderHeight_<1||renderWidth_>4096||renderHeight_>4096)throw std::runtime_error("Invalid logical viewport");
    const auto count=std::size_t(renderWidth_)*renderHeight_;
    ground_.assign(count,0x10c3);groundDepth_.assign(count,65535);groundAlpha_.assign(count,128);vehicleCoverage_.resize(count);
    const auto origin=viewportOrigin();
    std::vector<const MapCell*> order;order.reserve(assets_.map.cells.size());for(const auto& c:assets_.map.cells)order.push_back(&c);
    std::stable_sort(order.begin(),order.end(),[](auto a,auto b){return a->x+a->y<b->x+b->y;});
    for(const auto* c:order) {
        const auto& tile=assets_.tile(*c);const int left=(c->x-c->y)*30-30+tile.x-origin.x,top=(c->x+c->y)*15-15*c->z+tile.y-origin.y;
        const int base=terrainDepthBase((c->x+c->y)*15-15*c->z-origin.y,c->z);
        // Map light-source integration remains an adapter. The alpha remap and
        // original palette-row selection are recovered from the original blitters.
        const auto alpha=std::uint16_t(int(std::clamp((assets_.map.ambient+c->z*assets_.map.level)*128,0.0,255.0)));
        const auto& palette=terrainPalettes_[alphaShadeRow(alpha,1000,53)];
        for(int y=std::max(0,top);y<std::min(renderHeight_,top+tile.height);++y)for(int x=std::max(0,left);x<std::min(renderWidth_,left+tile.width);++x) {
            const auto source=std::size_t(y-top)*tile.width+x-left,dest=std::size_t(y)*renderWidth_+x;
            if(tile.coverage[source]&1) {
                const auto index=tile.basePixels[source];const auto before=groundDepth_[dest];
                terrainPixel(index,tile.baseDepth[source],base,palette[index],ground_[dest],groundDepth_[dest]);
                if(groundDepth_[dest]!=before||std::uint16_t(base+tile.baseDepth[source])==before)groundAlpha_[dest]=alpha;
            }
            if((tile.coverage[source]&2)&&tile.extraDepth[source]<32) {
                const auto index=tile.extraPixels[source];const auto before=groundDepth_[dest];
                terrainPixel(index,tile.extraDepth[source],base,palette[index],ground_[dest],groundDepth_[dest]);
                if(groundDepth_[dest]!=before||std::uint16_t(base+tile.extraDepth[source])==before)groundAlpha_[dest]=alpha;
            }
        }
    }
    previous_=camera;valid_=true;
}
void Renderer::prepareVehiclePart(const VehiclePart& model,PartRasterCache& cache,const Matrix& pose,const Simulation& sim) {
    if(model.voxels.sections.size()!=1)throw std::runtime_error("Multi-section voxel composition requires additional recovery");
    const int frame=sim.tick%model.animation.frames;
    // Bounded host cache: exact pose and HVA frame. Original full cache lifetime
    // and cross-body turret reuse are not reconstructed.
    bool same=cache.frame==frame;
    for(std::size_t i=0;i<pose.size();++i)same&=std::bit_cast<std::uint32_t>(cache.pose[i])==std::bit_cast<std::uint32_t>(pose[i]);
    if(!same) {
        const auto& section=model.voxels.sections.front();
        const auto shades=voxelSectionShades(assets_.rasterData,assets_.renderData,section.normalType,pose);
        const auto matrix=voxelMultiply(voxelIdentity(),voxelMultiply(pose,model.animation.at(frame,0)));
        cache.bitmap=rasterVoxel(assets_.rasterData,section,matrix,shades,assets_.voxelPalette);cache.pose=pose;cache.frame=frame;
    }
}
void Renderer::vehiclePart(const VehiclePart& model,PartRasterCache& cache,const Matrix& pose,const Simulation& sim) {
    prepareVehiclePart(model,cache,pose,sim);
    const auto& bitmap=cache.bitmap;const auto& box=bitmap.rectangle;
    const auto origin=viewportOrigin();const auto location=worldPixels(heightScale_,{sim.drive.position.x,sim.drive.position.y,sim.elevation*104});
    const PixelPoint destination{location.x-origin.x+box[0],location.y-origin.y+box[1]};
    const auto stats=blitUnit(bitmap.pixels,256,256,{box[2],box[3],box[4],box[5]},destination,{0,0,renderWidth_,renderHeight_},flatUnitDepthAdjust(heightScale_,sim.elevation*104),1000,
             unitPalettes_,renderWidth_,renderHeight_,colors_,depth_,alpha_,&vehicleCoverage_);
    vehiclePixels+=stats.visible;terrainRejections+=stats.rejected;

}
void Renderer::vehicleShadow(const Matrix& model,const Simulation& sim) {
    // Bounded indexed staging adapter: part pixels share the original scratch
    // center. Its lifetime/actor integration is not a recovered cache manager.
    Bytes stencil(65536);
    for(const auto* part:{&body_,&turret_,&barrel_}) {
        const auto& frame=part->bitmap;const auto& b=frame.rectangle;
        for(int y=0;y<b[5];++y)for(int x=0;x<b[4];++x) {
            const int dx=128+b[0]+x,dy=128+b[1]+y;
            if(dx>=0&&dy>=0&&dx<256&&dy<256) {
                const auto index=frame.pixels.at(std::size_t(b[3]+y)*256+b[2]+x);
                if(index)stencil[std::size_t(dy)*256+dx]=index;
            }
        }
    }
    const auto pose=voxelMultiply(model,assets_.body.animation.at(sim.tick%assets_.body.animation.frames,0));
    const auto shadow=rasterVoxelShadow(assets_.body.voxels.sections[0],pose,voxelCameraMatrix(assets_.rasterData),
                        voxelShadowOffset(assets_.rasterData,assets_.renderData.lightAngle),{stencil,256,256,{0,0}});
    const auto& b=shadow.rectangle;const auto origin=viewportOrigin();
    const auto at=worldPixels(heightScale_,{sim.drive.position.x,sim.drive.position.y,sim.elevation*104});
    const auto stats=blitShadow(shadow.pixels,256,256,{b[2],b[3],b[4],b[5]},{at.x-origin.x+b[0],at.y-origin.y+b[1]},
                       {0,0,renderWidth_,renderHeight_},flatUnitDepthAdjust(heightScale_,sim.elevation*104),renderWidth_,renderHeight_,colors_,depth_);
    shadowPixels=stats.visible;
}
void Renderer::draw(const Simulation& sim,bool terrainOcclusion,bool shadows) {
    if(!valid_||!(camera==previous_)) terrain();colors_=ground_;depth_=groundDepth_;alpha_=groundAlpha_;terrainRejections=0;
    vehiclePixels=0;std::fill(vehicleCoverage_.begin(),vehicleCoverage_.end(),0);
    if(!terrainOcclusion)std::fill(depth_.begin(),depth_.end(),65535); // diagnostic comparison only
    const auto at=project(sim.position.x,sim.position.y,sim.elevation);
    const auto body=sim.drive.body.current(sim.tick),turret=sim.drive.turret.current(sim.tick);
    const auto cameraMatrix=voxelCameraMatrix(assets_.rasterData);
    const auto bodyPose=voxelMultiply(cameraMatrix,voxelBodyMatrix(assets_.rasterData,body));
    const auto turretPose=voxelMultiply(cameraMatrix,voxelTurretMatrix(assets_.rasterData,body,turret));
    prepareVehiclePart(assets_.body,body_,bodyPose,sim);prepareVehiclePart(assets_.turret,turret_,turretPose,sim);prepareVehiclePart(assets_.barrel,barrel_,turretPose,sim);
    shadowPixels=0;if(shadows)vehicleShadow(voxelBodyMatrix(assets_.rasterData,body),sim);
    vehiclePart(assets_.body,body_,bodyPose,sim);
    if(barrelAfterTurret(turret)){vehiclePart(assets_.turret,turret_,turretPose,sim);vehiclePart(assets_.barrel,barrel_,turretPose,sim);}
    else {vehiclePart(assets_.barrel,barrel_,turretPose,sim);vehiclePart(assets_.turret,turret_,turretPose,sim);}
    for(int y=0;y<height;++y)for(int x=0;x<width;++x) {
        const int sx=std::min(renderWidth_-1,int(x/camera.zoom)),sy=std::min(renderHeight_-1,int(y/camera.zoom));
        pixels[std::size_t(y)*width+x]=expand565(colors_[std::size_t(sy)*renderWidth_+sx]);
    }
    if(sim.selected && sim.drive.hasDestination) {
        // Temporary command marker shows the actual queued-route endpoint.
        const auto goal=project(sim.drive.destination.x/256.0,sim.drive.destination.y/256.0,sim.elevation);
        for(int i=-7;i<=7;++i) {
            auto put=[&](int x,int y){if(x>=0&&y>=0&&x<width&&y<height)pixels[std::size_t(y)*width+x]=0xfff7dc70;};
            put(int(goal.x)+i,int(goal.y));put(int(goal.x),int(goal.y)+i);
        }
    }
    if(sim.selected) {
        const int r=int(31*camera.zoom),h=int(21*camera.zoom);
        for(int i=0;i<11;++i) for(int sx:{-1,1}) for(int sy:{-1,1}) {
            auto put=[&](int x,int y){if(x>=0&&y>=0&&x<width&&y<height) pixels[std::size_t(y)*width+x]=0xff69f07f;};
            put(int(at.x)+sx*(r-i),int(at.y-8*camera.zoom)+sy*h);put(int(at.x)+sx*r,int(at.y-8*camera.zoom)+sy*(h-i));
        }
    }
}
bool Renderer::hitTank(const Simulation& sim,double x,double y) const {auto p=project(sim.position.x,sim.position.y,sim.elevation);return std::abs(x-p.x)<36*camera.zoom&&std::abs(y-(p.y-8*camera.zoom))<25*camera.zoom;}
void Renderer::writePpm(const std::filesystem::path& path) const {
    std::ofstream f(path,std::ios::binary);if(!f) throw std::runtime_error("Cannot write preview");f<<"P6\n"<<width<<" "<<height<<"\n255\n";
    for(auto p:pixels) {const char b[3]={char(p>>16),char(p>>8),char(p)};f.write(b,3);}if(!f) throw std::runtime_error("Preview write failed");
}
}
