// SPDX-License-Identifier: GPL-3.0-or-later
#include "assets/UnitModels.hpp"
#include <iostream>
#include <stdexcept>
using namespace ra2;
int main(){try{
    UnitModelServices s;s.open=[](std::string_view)->ModelToken{throw std::runtime_error("Unexpected resource service");};
    const OrdinaryUnitModels initial{.image="HTNK"};
    for(int i=0;i<9;++i) {
        auto t=initial;
        switch(i) {
        case 0:t.image="";break;
        case 1:t.image=std::string(25,'X');break;
        case 2:t.image="a/b";break;
        case 3:t.image="a\\b";break;
        case 4:t.image="C:x";break;
        case 5:t.image=std::string("a\0b",3);break;
        case 6:t.turret=0;break;
        case 7:t.turretCount=1;break;
        case 8:t.turretCount=-1;break;
        }
        bool refused=false;
        try{loadOrdinaryUnitModels(t,s);}catch(const std::invalid_argument&){refused=true;}
        if(!refused)throw std::runtime_error("Unsupported model profile accepted");
    }
    std::cout<<"Nine model domain/path guards: PASS\n";
}catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
