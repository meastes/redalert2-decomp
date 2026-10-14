// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "assets/Shp.hpp"
#include "render/Composition.hpp"
namespace ra2 {
struct TerrainDrawInputs {int frame=0,flags=0,zAdjust=0,gradient=0,brightness=0;};
// Healthy, nonanimated, ordinary terrain converter profile only.
std::array<TerrainDrawInputs,2> staticTerrainDrawInputs(int frames,int heightInPixels,std::int16_t cellTerrainLight);
BlitStats blitTerrainFrame(const ShpImage&,const TerrainDrawInputs&,PixelPoint location,PixelRect clip,
                       const std::vector<Palette16>& palettes,int width,int height,
                       std::vector<std::uint16_t>& colors,std::vector<std::uint16_t>& depth,
                       const std::vector<std::uint16_t>& alpha);
}
