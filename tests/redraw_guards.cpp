// SPDX-License-Identifier: GPL-3.0-or-later
#include "render/Redraw.hpp"
#include <iostream>
#include <limits>
#include <stdexcept>
using namespace ra2;
int main(){try{
    for(int mode=0;mode<4;++mode){
        DirtyRegionQueue q;int events=0,calls=0;
        if(mode==0)q.count=-1;
        if(mode==1)q.count=1;
        if(mode==2){q.slots.push_back({{0,0,1,1},0});q.count=1;q.ownsAllocation=true;q.growth=std::numeric_limits<int>::max();}
        DirtyRegionGrowth grow=mode==3?DirtyRegionGrowth{}:DirtyRegionGrowth([&](auto&,int){++calls;return false;});
        bool refused=false;
        try{registerDirtyRegion(q,{{10,10,1,1},0},grow,[&](auto){++events;});}
        catch(const std::invalid_argument&){refused=true;}
        if(!refused||events||calls)throw std::runtime_error("Native dirty-region domain guard failed");
    }
    std::cout<<"Dirty-region storage, overflow and missing allocator guards: PASS\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
