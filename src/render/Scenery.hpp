// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "assets/Shp.hpp"
#include "render/Composition.hpp"
namespace ra2 {
struct TreeDrawInputs {int frame=0,flags=0,zAdjust=0,gradient=0,brightness=0;};
// Healthy, nonanimated, ordinary terrain converter profile only.
std::array<TreeDrawInputs,2> treeDrawInputs(int frames,int heightInPixels,std::int16_t cellTerrainLight);
BlitStats blitTreeFrame(const ShpImage&,const TreeDrawInputs&,PixelPoint location,PixelRect clip,
                       const std::vector<Palette16>& palettes,int width,int height,
                       std::vector<std::uint16_t>& colors,std::vector<std::uint16_t>& depth,
                       const std::vector<std::uint16_t>& alpha);
}
