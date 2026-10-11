// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "assets/Archive.hpp"
#include "assets/Formats.hpp"
#include "assets/MovementData.hpp"
#include <set>

namespace ra2 {
struct VehiclePart { VoxelModel voxels; Animation animation; };
class GameAssets {
public:
    AssetStore store;
    std::shared_ptr<const DriveData> driveData;
    MapData map;
    Palette terrainPalette,unitPalette;
    std::map<std::uint32_t,std::vector<TileImage>> tiles;
    VehiclePart body,turret,barrel;
    int rot=0,speed=0;
    bool passive=false;
    std::string mapName;
    std::map<std::pair<int,int>,std::size_t> cellIndex;
    std::set<std::pair<int,int>> occupied;
    GameAssets(const std::filesystem::path& root,const std::string& mapFile,
               const std::filesystem::path& directionFile="private/derived/direction-data.bin");
    const MapCell* cell(int x,int y) const;
    const TileImage& tile(const MapCell& c) const;
    bool clearCell(int x,int y,int z) const;
    std::pair<int,int> spawn() const;
};
}
