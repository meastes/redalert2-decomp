// SPDX-License-Identifier: GPL-3.0-or-later
#include "render/SurfaceRadarPixel.hpp"
#include <iostream>
#include <sstream>
using namespace ra2;
namespace {
void need(bool v){if(!v)throw std::invalid_argument("Radar pixel fixture domain");}
const std::array<float,7> scales={1,.5f,2,.75f,-1,0x1p-149f,3};
const std::array<std::array<std::int32_t,6>,3> shiftValues={{{11,3,0,3,5,2},{10,3,0,3,5,3},{31,31,33,-1,-32,40}}};
void run(std::istream& in){
 char op;std::array<std::int64_t,33> f{};need(bool(in>>op)&&op=='R');for(auto& v:f)need(bool(in>>v));std::string tail;need(!(in>>tail));
 for(int i=0;i<33;++i)need(f[i]>=INT32_MIN&&f[i]<=((i==23)?std::int64_t(UINT32_MAX):INT32_MAX));
 need(f[0]>=0&&f[0]<=1&&f[1]>=-1&&f[1]<3&&f[2]>=-2&&f[2]<=8&&f[3]>=-2&&f[3]<=8&&f[6]>=0&&f[6]<7&&f[10]>=0&&f[10]<=255&&f[11]>=0&&f[11]<=255&&f[12]>=-1&&f[12]<=3&&f[13]>=0&&f[13]<=3&&f[18]>=-1&&f[18]<3&&f[22]!=0&&f[24]>=0&&f[24]<3&&f[31]>=0&&f[31]<=12&&f[32]>=0&&f[32]<65536&&(!f[0]||f[9]!=0));for(int i=14;i<=17;++i)need(f[i]>=0&&f[i]<8);
 int houses[3]={0,1,2},actors[3]={0,1,2};const void* owners[3]={&houses[0],&houses[1],&houses[2]};const void* current=f[1]<0?nullptr:&houses[f[1]];
 std::int32_t mode=f[9],screenX=f[29],screenY=f[30],frame=f[21];float scale=scales[f[6]];std::int32_t ox=f[7],oy=f[8];std::array<std::int32_t,6> shifts=shiftValues[f[24]];
 RefreshSurfaceVirtuals tables[2];RefreshSurface surfaces[2]={{&tables[0],std::int32_t(f[2]),std::int32_t(f[3])},{&tables[1],5,2}};auto* first=&surfaces[0];auto* second=&surfaces[1];RefreshRect point={std::int32_t(f[4]),std::int32_t(f[5]),123,456},dirty={std::int32_t(f[25]),std::int32_t(f[26]),std::int32_t(f[27]),std::int32_t(f[28])};
 SurfaceMarkEntry entries[3];for(int i=0;i<3;++i)entries[i]={&actors[i],point[0],point[1],0xabc000u+unsigned(i)};
 if(f[13]==1)entries[0].x=fillAdd(entries[0].x,1);if(f[13]==2)for(auto& e:entries)e.x=fillAdd(e.x,10);if(f[13]==3){entries[0].x=0;entries[0].y=0;entries[1].x=1;entries[1].y=0;entries[2].x=2;entries[2].y=1;}
 SurfaceMarkBuckets roots[2];for(auto& b:roots[0])b={entries,std::int32_t(f[12])};for(auto& b:roots[1])b={{entries+1,2},2};auto* buckets=&roots[0];std::array<std::int32_t,3> starts,remaining;starts.fill(f[19]);remaining.fill(f[20]);SurfaceMarkScheme scheme{nullptr,0x1234};bool changed=false;RadarMapPoint* liveMap=nullptr;
 auto aid=[&](const void* p){for(int i=0;i<3;++i)if(p==&actors[i])return i;throw std::invalid_argument("Foreign radar actor");};auto hid=[&](const void* p){if(!p)return -1;for(int i=0;i<3;++i)if(p==&houses[i])return i;throw std::invalid_argument("Foreign radar House");};auto sid=[&](const RefreshSurface& s){need(&s==&surfaces[0]||&s==&surfaces[1]);return &s==&surfaces[1]?1:0;};
 auto mutate=[&](int stage){if(changed||f[31]!=stage)return;changed=true;const auto m=f[32];if(m&1){point[0]=1;point[1]=1;}if(m&2)first=&surfaces[1];if(m&4)second=&surfaces[0];if(m&8)mode=mode?0:1;if(m&16){entries[0].actor=&actors[2];entries[0].x=point[0];entries[0].y=point[1];}if(m&32)current=&houses[2];if(m&64)dirty={100,100,0,0};if(m&128){starts[0]=-1;remaining[0]=3;}if(m&256)shifts=shiftValues[2];if(m&512){screenX=INT32_MAX;screenY=INT32_MIN;}if(m&1024)buckets=&roots[1];if(m&2048)surfaces[0].table=&tables[1];if(m&4096)owners[0]=&houses[2];if(m&8192)for(auto& b:roots[0])b.count=0;if(m&16384)scheme.index330=0xabc;if(m&32768){need(liveMap!=nullptr);*liveMap={111,222,333};}};
 for(int k=0;k<2;++k){tables[k].rect78=[&](auto& s,auto& r){auto* out=refreshSurfaceRect(s,r);std::cout<<"G "<<sid(s)<<' '<<s.width<<' '<<s.height<<' ';mutate(1);return out;};tables[k].width7C=refreshSurfaceWidth;tables[k].height80=refreshSurfaceHeight;}
 RadarPixelVirtuals pixelTables[2];for(int k=0;k<2;++k){pixelTables[k].get28=[&,k](auto& s,auto& p){std::cout<<"V "<<k<<' '<<sid(s)<<' '<<p[0]<<' '<<p[1]<<' '<<f[23]<<' ';mutate(11);return std::uint32_t(f[23]);};pixelTables[k].set24=[&,k](auto& s,auto& p,auto color){std::cout<<"W "<<k<<' '<<sid(s)<<' '<<p[0]<<' '<<p[1]<<' '<<color<<' ';mutate(12);};}
 auto discovery=[&](RadarMapPoint& p,int which){liveMap=&p;const auto value=std::uint8_t(f[which==1?10:11]);std::cout<<(which==1?"H ":"I ")<<p.x<<' '<<p.y<<' '<<p.z<<' '<<unsigned(value)<<' ';mutate(which==1?3:4);return value;};
 RadarPixelServices s{current,mode,first,second,scale,ox,oy,screenX,screenY,dirty,buckets,shifts,frame,
 [&](auto* t)->const RadarPixelVirtuals&{need(t==&tables[0]||t==&tables[1]);return pixelTables[t==&tables[1]];},
 [&](auto& p){liveMap=&p;std::cout<<"F "<<p.x<<' '<<p.y<<' '<<p.z<<' ';mutate(2);return -37;},[&](auto& p){return discovery(p,1);},[&](auto& p){return discovery(p,2);},
 [&](const void* p){return owners[aid(p)];},[&](const void* p){const auto h=hid(p);const auto result=std::uint8_t((f[14]>>h)&1);std::cout<<"L "<<h<<' '<<unsigned(result)<<' ';mutate(5);return result;},
 [&](const void* p){const auto a=aid(p);std::cout<<"T "<<a<<' ';mutate(6);return std::uint8_t((f[15]>>a)&1);},
 [&](const void* h,const void* p){const auto a=aid(p);const auto result=std::uint8_t((f[16]>>a)&1);std::cout<<"A "<<hid(h)<<' '<<a<<' '<<unsigned(result)<<' ';mutate(7);return result;},
 [&](const void* p){const auto a=aid(p);const auto result=std::uint8_t((f[17]>>a)&1?255:0);std::cout<<"C "<<a<<' '<<unsigned(result)<<' ';mutate(8);return result;},
 [&](const void* p,std::uint32_t arg)->const void*{need(arg==0);const void* result=f[18]<0?nullptr:&houses[f[18]];std::cout<<"O "<<aid(p)<<' '<<hid(result)<<' ';mutate(9);return result;},
 [&](const void* p){const auto h=hid(p);return std::array<std::uint8_t,3>{std::uint8_t(19+h*77),std::uint8_t(37+h*33),std::uint8_t(251-h*61)};},
 [&](auto category){need(category==1);std::cout<<"S ";mutate(10);return &scheme;},
 [&](const void* p)->RadarPixelTimer{const auto a=aid(p);return {starts[a],remaining[a]};},[&]{std::cout<<"B "<<f[22]<<' ';return std::int32_t(f[22]);},
 [&](auto at,auto value){std::cout<<"D "<<at<<' '<<value<<' ';}};
 if(f[0]){SurfaceRefreshScratch scratch{};SurfaceRefreshServices refresh{mode,first,second,[]{throw std::logic_error("zero-mode parent unsupported");},[&](auto& p){point=p;refreshRadarPixel(point,s);p=point;}};refreshSurfaces(refresh,scratch);}else refreshRadarPixel(point,s);
 std::cout<<"R "<<hid(current)<<' '<<mode<<' '<<sid(*first)<<' '<<sid(*second)<<' '<<(buckets==&roots[1])<<' '<<changed<<' '<<(surfaces[0].table==&tables[1])<<' ';for(auto v:point)std::cout<<v<<' ';for(auto v:dirty)std::cout<<v<<' ';std::cout<<screenX<<' '<<screenY<<' '<<scheme.index330<<' ';for(auto v:shifts)std::cout<<v<<' ';for(auto p:owners)std::cout<<hid(p)<<' ';for(int i=0;i<3;++i)std::cout<<starts[i]<<' '<<remaining[i]<<' ';for(auto& e:entries)std::cout<<aid(e.actor)<<' '<<e.x<<' '<<e.y<<' ';std::cout<<roots[0][0].count<<'\n';
}
void guards(){
 const auto old=std::fegetround();need(std::fesetround(FE_UPWARD)==0);auto p=projectRadarPoint(1,2,1,0,0);need(p.x==640&&p.y==384&&std::fegetround()==FE_UPWARD);bool refused=false;try{projectRadarPoint(0,0,0,0,0);}catch(const std::invalid_argument&){refused=true;}need(refused&&std::fegetround()==FE_UPWARD);std::fesetround(old);
 const void* current=nullptr;std::int32_t mode=0,zero=0;float scale=0;RefreshSurface* surface=nullptr;SurfaceMarkBuckets* buckets=nullptr;RefreshRect dirty{1,2,3,4},point{};std::array<std::int32_t,6> shifts{};RadarPixelServices s{current,mode,surface,surface,scale,zero,zero,zero,zero,dirty,buckets,shifts,zero,{},{},{},{},{},{},{},{},{},{},{},{},{},{},{}};refreshRadarPixel(point,s);need(dirty==RefreshRect({1,2,3,4}));
 std::cout<<"surface radar pixel guards PASS\n";
}
}
int main(int argc,char** argv){try{if(argc==2&&std::string(argv[1])=="--guards"){guards();return 0;}need(argc==1);std::string line;while(std::getline(std::cin,line)){std::istringstream in(line);run(in);}return 0;}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
