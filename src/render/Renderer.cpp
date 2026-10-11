// SPDX-License-Identifier: GPL-3.0-or-later
#include "render/Renderer.hpp"
#include <algorithm>
#include <cmath>
#include <fstream>
#include <numeric>

namespace ra2 {
namespace {
constexpr double Root3=1.7320508075688772;
int shadeRow(const MapData& map,int elevation) {
    // Host map-light integration, not the original cell/LightSource pipeline.
    return int(std::clamp((map.ambient+elevation*map.level)*26,0.0,52.0));
}
}
Renderer::Renderer(const GameAssets& assets,int w,int h):assets_(assets),width(w),height(h),pixels(std::size_t(w)*h) {
    if(w<=0||h<=0||w>4096||h>4096) throw std::runtime_error("Invalid framebuffer size");
    if(!std::isfinite(assets.map.ambient)||!std::isfinite(assets.map.level))throw std::runtime_error("Invalid map lighting");
    for(auto tint:assets.map.tint)if(!std::isfinite(tint))throw std::runtime_error("Invalid map tint");
    ground_.resize(pixels.size());groundDepth_.resize(pixels.size());colors_.resize(pixels.size());depth_.resize(pixels.size());
    vehicleCoverage_.resize(pixels.size());
    std::array<int,3> tint{};for(int i=0;i<3;++i)tint[i]=int(std::clamp(assets.map.tint[i],0.0,2.0)*1000);
    std::array<std::uint8_t,256> affected;affected.fill(1);
    terrainPalettes_=lightPalette(assets.renderData,assets.terrainPalette,tint,53,affected);
    unitPalettes_=lightPalette(assets.renderData,assets.unitPalette,tint,53,affected);
}
int Renderer::depthValue(double worldDepth) const {
    // Shared depth-space adapter for recovered voxel buffers and TMP planes.
    // Quarter-pixel depth, smaller is nearer. The primitive test/store is recovered;
    // this projection/quantization and camera-relative origin are not original.
    return std::clamp(int(std::lround(32768-4*(worldDepth-camera.y*Root3))),0,65534);
}
Point Renderer::project(double x,double y,double z) const {
    return {width*0.5+((x-y)*30-camera.x)*camera.zoom,height*0.5+((x+y)*15-z*15-camera.y)*camera.zoom};
}
Position Renderer::unproject(double x,double y,double z) const {
    const double a=((x-width*0.5)/camera.zoom+camera.x)/30;
    const double b=((y-height*0.5)/camera.zoom+camera.y+z*15)/15;
    return {(a+b)/2,(b-a)/2};
}
void Renderer::center(const Simulation& sim) {camera.x=(sim.position.x-sim.position.y)*30;camera.y=(sim.position.x+sim.position.y)*15-sim.elevation*15;}
void Renderer::terrain() {
    std::fill(ground_.begin(),ground_.end(),0x10c3);std::fill(groundDepth_.begin(),groundDepth_.end(),65535);
    std::vector<const MapCell*> order;order.reserve(assets_.map.cells.size());for(const auto& c:assets_.map.cells) order.push_back(&c);
    std::stable_sort(order.begin(),order.end(),[](auto a,auto b){return a->x+a->y<b->x+b->y;});
    for(const auto* c:order) {
        const auto& t=assets_.tile(*c);const auto at=project(c->x+0.5,c->y+0.5,c->z);
        const double left=at.x+(t.x-30)*camera.zoom,top=at.y+(t.y-15)*camera.zoom;
        const int x0=std::max(0,int(std::floor(left))),y0=std::max(0,int(std::floor(top)));
        const int x1=std::min(width,int(std::ceil(left+t.width*camera.zoom))),y1=std::min(height,int(std::ceil(top+t.height*camera.zoom)));
        if(x1<=x0||y1<=y0) continue;
        const auto& palette=terrainPalettes_[shadeRow(assets_.map,c->z)];
        const double baseDepth=(c->x+c->y)*15*Root3+c->z*5*Root3;
        for(int y=y0;y<y1;++y) {
            const int sy=int(std::floor((y+0.5-top)/camera.zoom));if(sy<0||sy>=t.height) continue;
            for(int x=x0;x<x1;++x) {
                const int sx=int(std::floor((x+0.5-left)/camera.zoom));if(sx<0||sx>=t.width) continue;
                const auto source=std::size_t(sy)*t.width+sx,destination=std::size_t(y)*width+x;
                const auto index=t.pixels[source];
                const int z=depthValue(baseDepth+(14.5-t.depth[source])*Root3);
                depthPixel(index,z,palette[index],ground_[destination],groundDepth_[destination]);
            }
        }
    }
    previous_=camera;valid_=true;
}
void Renderer::vehiclePart(const VehiclePart& model,PartRasterCache& cache,const Matrix& pose,const Simulation& sim) {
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
    const auto& bitmap=cache.bitmap;const auto& box=bitmap.rectangle;
    const auto origin=project(sim.position.x,sim.position.y,sim.elevation);
    const double left=origin.x+box[0]*camera.zoom,top=origin.y+box[1]*camera.zoom;
    const int x0=std::max(0,int(std::floor(left))),y0=std::max(0,int(std::floor(top)));
    const int x1=std::min(width,int(std::ceil(left+box[4]*camera.zoom))),y1=std::min(height,int(std::ceil(top+box[5]*camera.zoom)));
    const auto& palette=unitPalettes_[shadeRow(assets_.map,sim.elevation)];
    const double worldDepth=(sim.position.x+sim.position.y)*15*Root3+sim.elevation*5*Root3;
    for(int y=y0;y<y1;++y)for(int x=x0;x<x1;++x) {
        const int sx=box[2]+int(std::floor((x+0.5-left)/camera.zoom)),sy=box[3]+int(std::floor((y+0.5-top)/camera.zoom));
        if(sx<0||sy<0||sx>=256||sy>=256)continue;
        const auto source=std::size_t(sy)*256+sx,destination=std::size_t(y)*width+x;
        const auto index=bitmap.pixels[source];if(!index)continue;
        // Placement/zoom and this auxiliary depth projection are host adapters.
        // Indexed coverage before compositing is compared to the full original section pipeline.
        const int z=depthValue(worldDepth+bitmap.depth[source]);
        if(z>=groundDepth_[destination])++terrainRejections;
        if(z<depth_[destination]&&!vehicleCoverage_[destination]){vehicleCoverage_[destination]=1;++vehiclePixels;}
        depthPixel(index,z,palette[index],colors_[destination],depth_[destination]);
    }
}
void Renderer::draw(const Simulation& sim,bool terrainOcclusion) {
    if(!valid_||!(camera==previous_)) terrain();colors_=ground_;depth_=groundDepth_;terrainRejections=0;
    vehiclePixels=0;std::fill(vehicleCoverage_.begin(),vehicleCoverage_.end(),0);
    if(!terrainOcclusion)std::fill(depth_.begin(),depth_.end(),65535); // diagnostic comparison only
    const auto at=project(sim.position.x,sim.position.y,sim.elevation);
    // Temporary soft ellipse shadow; source shadow/rasterization rules remain unverified.
    const int rx=int(24*camera.zoom),ry=int(11*camera.zoom);
    for(int y=-ry;y<=ry;++y) for(int x=-rx;x<=rx;++x) if(double(x*x)/std::max(1,rx*rx)+double(y*y)/std::max(1,ry*ry)<=1) {
        const int px=int(at.x)+x,py=int(at.y)+y;if(px>=0&&py>=0&&px<width&&py<height) {
            const auto i=std::size_t(py)*width+px;
            const double d=(sim.position.x+sim.position.y)*15*Root3+sim.elevation*5*Root3+y/camera.zoom*Root3;
            if(!terrainOcclusion||depthValue(d)<=groundDepth_[i]+4)colors_[i]=(colors_[i]&0xf7de)>>1;
        }
    }
    const auto body=sim.drive.body.current(sim.tick),turret=sim.drive.turret.current(sim.tick);
    const auto cameraMatrix=voxelCameraMatrix(assets_.rasterData);
    const auto bodyPose=voxelMultiply(cameraMatrix,voxelBodyMatrix(assets_.rasterData,body));
    const auto turretPose=voxelMultiply(cameraMatrix,voxelTurretMatrix(assets_.rasterData,body,turret));
    vehiclePart(assets_.body,body_,bodyPose,sim);
    vehiclePart(assets_.turret,turret_,turretPose,sim);
    vehiclePart(assets_.barrel,barrel_,turretPose,sim);
    std::transform(colors_.begin(),colors_.end(),pixels.begin(),expand565);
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
