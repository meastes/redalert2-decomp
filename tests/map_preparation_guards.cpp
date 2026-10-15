// SPDX-License-Identifier: GPL-3.0-or-later
#include "assets/MapPreparation.hpp"
#include <iostream>
using namespace ra2;
template<class F>void refused(F f){try{f();}catch(const std::exception&){return;}throw std::runtime_error("Expected safety refusal");}
int main(){try{
    std::vector<int> slots(512*512,-1);std::vector<MapPreparationCell> cells(1);unsigned called=0;
    MapPreparationServices services;refused([&]{prepareMapCells(2,slots,cells,services);});
    services.initializeLighting=[&](int){++called;};services.recalculate=[&](int,int){++called;};
    for(int profile:{0,1}){cells[0].attachedTag=profile==0;cells[0].attributes.overlay=profile==1?0:-1;refused([&]{prepareMapCells(2,slots,cells,services);});}
    if(called)throw std::runtime_error("Unsupported profile invoked a child");
    cells[0].attachedTag=false;cells[0].attributes.overlay=-1;
    refused([&]{prepareMapCells(1,slots,cells,services);});slots[1025]=1;refused([&]{prepareMapCells(2,slots,cells,services);});
    refused([&]{prepareMapCells(2,std::span<const int>(slots).first(4),cells,services);});
    std::cout<<"Map preparation native domain guards: PASS\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
