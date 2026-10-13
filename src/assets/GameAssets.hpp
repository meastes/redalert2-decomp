// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "assets/Archive.hpp"
#include "assets/Formats.hpp"
#include "assets/MovementData.hpp"
#include "assets/RenderData.hpp"
#include "assets/RasterData.hpp"
#include <set>

namespace ra2 {
struct VehiclePart { VoxelModel voxels; Animation animation; };
class GameAssets {
public:
    AssetStore store;
    std::shared_ptr<const DriveData> driveData;
    RenderData renderData;
    RasterData rasterData;
    VoxelPalette voxelPalette;
    MapData map;
    Palette terrainPalette,unitPalette,stagingPalette;
    std::map<std::string,HsvColor> playerColors; // named [Colors] inputs, no house-ID assumptions
    std::map<std::uint32_t,std::vector<TileImage>> tiles;
    VehiclePart body,turret,barrel;
    int rot=0,speed=0;
    bool passive=false;
    bool noShadow=false,disableShadowCache=false;
    bool hasPlacedLights=false; // unsupported actor/source creation, checked by renderer
    std::string mapName;
    std::map<std::pair<int,int>,std::size_t> cellIndex;
    std::set<std::pair<int,int>> occupied;
    GameAssets(const std::filesystem::path& root,const std::string& mapFile,
               const std::filesystem::path& directionFile="private/derived/direction-data.bin",
               const std::filesystem::path& renderFile="private/derived/render-data.bin",
               const std::filesystem::path& rasterFile="private/derived/raster-data.bin");
    const MapCell* cell(int x,int y) const;
    const TileImage& tile(const MapCell& c) const;
    bool clearCell(int x,int y,int z) const;
    std::pair<int,int> spawn() const;
};
}
