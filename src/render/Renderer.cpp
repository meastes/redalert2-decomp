// SPDX-License-Identifier: GPL-3.0-or-later
#include "render/Renderer.hpp"
#include <algorithm>
#include <cmath>
#include <fstream>
#include <numbers>
#include <numeric>

namespace ra2 {
namespace {
constexpr double Root3=1.7320508075688772;
int shadeRow(const MapData& map,int elevation) {
    // Host map-light integration, not the original cell/LightSource pipeline.
    return int(std::clamp((map.ambient+elevation*map.level)*26,0.0,52.0));
}
}
static std::vector<Face> mesh(const VehiclePart& model) {
    std::vector<Face> faces;
    constexpr int neighbor[6][3]={{-1,0,0},{1,0,0},{0,-1,0},{0,1,0},{0,0,-1},{0,0,1}};
    constexpr int corners[6][4][3]={{{0,0,0},{0,0,1},{0,1,1},{0,1,0}},{{1,0,0},{1,1,0},{1,1,1},{1,0,1}},{{0,0,0},{1,0,0},{1,0,1},{0,0,1}},{{0,1,0},{0,1,1},{1,1,1},{1,1,0}},{{0,0,0},{0,1,0},{1,1,0},{1,0,0}},{{0,0,1},{1,0,1},{1,1,1},{0,1,1}}};
    for(std::size_t si=0;si<model.voxels.sections.size();++si) {
        const auto& s=model.voxels.sections[si];const int sx=s.size[0],sy=s.size[1],sz=s.size[2];
        Bytes solid(std::size_t(sx)*sy*sz);auto index=[&](int x,int y,int z){return (z*sy+y)*sx+x;};
        for(const auto& v:s.voxels) solid[index(v.x,v.y,v.z)]=1;
        const Vec3 step{(s.max.x-s.min.x)/sx,(s.max.y-s.min.y)/sy,(s.max.z-s.min.z)/sz};
        for(const auto& v:s.voxels) for(int side=0;side<6;++side) {
            const int nx=v.x+neighbor[side][0],ny=v.y+neighbor[side][1],nz=v.z+neighbor[side][2];
            if(nx>=0&&ny>=0&&nz>=0&&nx<sx&&ny<sy&&nz<sz&&solid[index(nx,ny,nz)]) continue;
            Face f;f.color=v.color;f.normal=v.normal;f.axis=side;f.section=si;
            for(int k=0;k<4;++k) f.corners[k]={s.min.x+(v.x+corners[side][k][0])*step.x,s.min.y+(v.y+corners[side][k][1])*step.y,s.min.z+(v.z+corners[side][k][2])*step.z};
            faces.push_back(f);
        }
    }
    return faces;
}
Renderer::Renderer(const GameAssets& assets,int w,int h):assets_(assets),width(w),height(h),pixels(std::size_t(w)*h) {
    if(w<=0||h<=0||w>4096||h>4096) throw std::runtime_error("Invalid framebuffer size");
    if(!std::isfinite(assets.map.ambient)||!std::isfinite(assets.map.level))throw std::runtime_error("Invalid map lighting");
    for(auto tint:assets.map.tint)if(!std::isfinite(tint))throw std::runtime_error("Invalid map tint");
    ground_.resize(pixels.size());groundDepth_.resize(pixels.size());colors_.resize(pixels.size());depth_.resize(pixels.size());
    vehicleCoverage_.resize(pixels.size());
    body_=mesh(assets.body);turret_=mesh(assets.turret);barrel_=mesh(assets.barrel);
    std::array<int,3> tint{};for(int i=0;i<3;++i)tint[i]=int(std::clamp(assets.map.tint[i],0.0,2.0)*1000);
    std::array<std::uint8_t,256> affected;affected.fill(1);
    terrainPalettes_=lightPalette(assets.renderData,assets.terrainPalette,tint,53,affected);
    unitPalettes_=lightPalette(assets.renderData,assets.unitPalette,tint,53,affected);
}
int Renderer::depthValue(double worldDepth) const {
    // Shared depth-space adapter for the existing triangle camera and TMP planes.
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
void Renderer::triangle(const std::array<Vec3,3>& p,std::uint8_t index,std::uint16_t color) {
    auto edge=[](Vec3 a,Vec3 b,float x,float y){return (b.x-a.x)*(y-a.y)-(b.y-a.y)*(x-a.x);};
    const float area=edge(p[0],p[1],p[2].x,p[2].y);if(std::abs(area)<0.00001f) return;
    const int minx=std::max(0,int(std::floor(std::min({p[0].x,p[1].x,p[2].x})))),maxx=std::min(width-1,int(std::ceil(std::max({p[0].x,p[1].x,p[2].x}))));
    const int miny=std::max(0,int(std::floor(std::min({p[0].y,p[1].y,p[2].y})))),maxy=std::min(height-1,int(std::ceil(std::max({p[0].y,p[1].y,p[2].y}))));
    for(int y=miny;y<=maxy;++y) for(int x=minx;x<=maxx;++x) {
        const float a=edge(p[1],p[2],x+0.5f,y+0.5f)/area,b=edge(p[2],p[0],x+0.5f,y+0.5f)/area,c=1-a-b;
        if(a<-0.0001f||b<-0.0001f||c<-0.0001f) continue;
        const float worldDepth=a*p[0].z+b*p[1].z+c*p[2].z;const auto i=std::size_t(y)*width+x;
        const int z=depthValue(worldDepth);if(index&&z>=groundDepth_[i])++terrainRejections;
        if(index&&z<depth_[i]&&!vehicleCoverage_[i]){vehicleCoverage_[i]=1;++vehiclePixels;}
        depthPixel(index,z,color,colors_[i],depth_[i]);
    }
}
void Renderer::vehiclePart(const VehiclePart& model,const std::vector<Face>& faces,std::uint16_t heading,const Simulation& sim) {
    const auto origin=project(sim.position.x,sim.position.y,sim.elevation);
    // Presentation adapter: 30-degree camera; zero heading is decreasing grid Y. Original rasterizer not recovered.
    const double angle=double(heading)*(2*std::numbers::pi/65536)-std::numbers::pi/2;
    const double cs=std::cos(angle),sn=std::sin(angle),root=std::sqrt(0.5);
    const double worldDepth=(sim.position.x+sim.position.y)*15*Root3+sim.elevation*5*Root3;
    // Lighting kernel and normal tables are recovered. Transforming its inputs
    // through this camera/model convention remains a presentation adapter.
    const Vec3 worldLight{float(-0.707106947*std::cos(assets_.renderData.lightAngle)),-0.707106947f,float(0.707106947*std::sin(assets_.renderData.lightAngle))};
    auto inverse=[&](Vec3 v){return Vec3{float(v.x*cs+v.y*sn),float(v.x*sn-v.y*cs),v.z};};
    std::vector<std::array<std::uint8_t,256>> shades;
    for(const auto& section:model.voxels.sections)
        shades.push_back(voxelShades(assets_.renderData,section.normalType,inverse(worldLight),inverse({0.612372436f,0.612372436f,0.5f})));
    const auto& palette=unitPalettes_[shadeRow(assets_.map,sim.elevation)];
    for(const auto& face:faces) {
        const auto& section=model.voxels.sections[face.section];const auto& m=model.animation.at(sim.tick%model.animation.frames,face.section);
        const auto& size=section.size;const Vec3 unit{(section.max.x-section.min.x)/size[0],(section.max.y-section.min.y)/size[1],(section.max.z-section.min.z)/size[2]};
        std::array<Vec3,4> projected{};
        for(int i=0;i<4;++i) {
            const auto v=face.corners[i];
            const double x=(m[0]*v.x+m[1]*v.y+m[2]*v.z+m[3]*section.scale*unit.x)*section.scale*12;
            const double y=-(m[4]*v.x+m[5]*v.y+m[6]*v.z+m[7]*section.scale*unit.y)*section.scale*12;
            const double z=(m[8]*v.x+m[9]*v.y+m[10]*v.z+m[11]*section.scale*unit.z)*section.scale*12;
            const double rx=x*cs-y*sn,ry=x*sn+y*cs;
            projected[i]={float(origin.x+(rx-ry)*root*camera.zoom),float(origin.y+((rx+ry)*root*0.5-z*0.8660254)*camera.zoom),float(worldDepth+(rx+ry)*root*0.8660254+z*0.5)};
        }
        const auto index=assets_.voxelPalette.lookup(face.color,shades[face.section][face.normal]);
        const auto color=palette[index];
        triangle({projected[0],projected[1],projected[2]},index,color);triangle({projected[0],projected[2],projected[3]},index,color);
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
    vehiclePart(assets_.body,body_,sim.drive.body.current(sim.tick),sim);
    vehiclePart(assets_.turret,turret_,sim.drive.turret.current(sim.tick),sim);
    vehiclePart(assets_.barrel,barrel_,sim.drive.turret.current(sim.tick),sim);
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
