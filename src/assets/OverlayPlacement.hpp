// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "assets/MapOverlayLoading.hpp"
#include "sim/Drive.hpp"

namespace ra2 {
// Selected temporary Object/Overlay fields. Base construction, identity-provider
// initialization, storage and eventual destruction remain explicit boundaries.
struct TransientMapOverlay {
    const OverlayTypeInputs* type=nullptr;
    Coord position{};
    std::uint8_t onMap=0,redraw=0,limbo=1,active=1;
    std::uint32_t identityToken=0;
};
struct OverlayPlacementCell {int overlay=-1;std::uint8_t data=0,slope=0;};
struct OverlayTransientRegistry {
    std::vector<std::uint32_t> slots;
    int count=0,growth=1;
    std::uint8_t owns=1;
};
struct OverlayPlacementServices {
    std::function<void(TransientMapOverlay&)> base;
    // Optional provider counter; initialization/association/lifetime supplied.
    // The actual identity child increments this uint32 before storing its token.
    std::uint32_t* identityCounter=nullptr;
    std::function<bool(int)> grow;
    std::function<void()> noAttachedAnimation,redraw;
    std::function<OverlayPlacementCell&(MapInputPosition)> cell;
    std::function<void(OverlayPlacementCell&)> resource;
    std::function<void(OverlayPlacementCell&,int)> recalculate;
    // Supplied retirement effects must clear active. Queue/cleanup/destruction
    // and ownership remain unrecovered at this boundary.
    std::function<void(TransientMapOverlay&)> retire;
    // role: 0 actor offset/size/value, 1 Cell, 2 registry count/slot,
    // 3 placement-global flag, 4 identity counter. Diagnostic only.
    std::function<void(unsigned,unsigned,unsigned,std::uint32_t)> store;
};
// Loading !=0, ordinary nonwall/nonbridge/no-animation type only. Unsupported
// special placement is refused before mutation. Resource/recalculation services
// may bind the separately recovered Cell kernels; their effects remain explicit.
bool markLoadedMapOverlay(TransientMapOverlay&,int mode,const OverlayPlacementServices&);
bool unlimboLoadedMapOverlay(TransientMapOverlay&,Coord,std::uint8_t enabled,
                            const OverlayPlacementServices&);
void constructLoadedMapOverlay(TransientMapOverlay&,const OverlayTypeInputs&,
    MapInputPosition,MapInputPosition invalid,int flag,int& placementFlag,
    std::uint32_t identity,OverlayTransientRegistry&,std::uint8_t enabled,
    const OverlayPlacementServices&);
}
