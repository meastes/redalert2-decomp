// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "assets/Archive.hpp"
#include "assets/Formats.hpp"
#include "assets/ResidentMapFloor.hpp"
#include "assets/LandCharacteristics.hpp"
#include "assets/TheaterTileInputs.hpp"
#include "assets/PreparedDriveTerrain.hpp"
#include "assets/MutableUnitMap.hpp"
#include <memory>
namespace ra2 {
struct MapRuntimeData {
    std::array<int,16> landMap{};
    std::array<std::uint8_t,9> frames{};
    MapFloorHeightState floor;
};
MapRuntimeData readMapRuntimeData(const Data&);
struct PreparedTerrainMapPolicy {
    bool deferCellTags=false;
    bool resourceValueOverrides=false; // Bounded map Value-only input association.
};
// Opt-in host file/record association around verified preparation. Initial
// fields, primary-image selection, raw overlay placement and empty actor/house
// registries remain adapters. This does not reconstruct scenario startup.
class PreparedTerrainMap {
public:
    std::vector<MapFinalizationCell> cells;
    std::vector<int> lightingLevels; // Captured at original pre-recalculation lighting call.
    std::vector<MapCellInput*> table;
    std::vector<int> slots;
    std::vector<MapTileImageInput> images;
    std::vector<MapTileAttributes> tiles;
    std::vector<std::string> filenames;
    std::vector<MapOverlayType> overlays;
    std::array<LandCharacteristic,12> land{};
    TheaterTileInputs theater;
    MapFloorHeightState initialFloor;
    MapCellAttributes initialFallback;
    std::array<int,16> landMap;
    std::array<float,11> wheelSpeeds;
    std::vector<MapResourceType> resourceTypes;
    ResidentCellInputs membershipResident;
    Bytes buffer4,buffer10;
    int width=0,height=0;
    int levelHeight=0,bridgeHeight=0;
    bool cellTagsDeferred=false; // Explicit host binding; MissionDefinition retains tags, no effects execute.
    double uphill=1,downhill=1.2;
    PreparedTerrainMap(const AssetStore&,const Ini& map,const MapRuntimeData&,int levelHeight,int bridgeHeight,PreparedTerrainMapPolicy policy={});
    PreparedTerrainMap(const PreparedTerrainMap&)=delete;
    PreparedTerrainMap& operator=(const PreparedTerrainMap&)=delete;
    const MapCellAttributes* find(int x,int y) const;
    UnitMapSeed unitSeed() const;
};
// Each simulation/preview/drawing context owns its lazy floor/fallback state.
// Immutable canonical Cells/images remain shared, with stable pointer identity.
class TerrainMapView {
    std::shared_ptr<const PreparedTerrainMap> map_;
public:
    MapFloorHeightState floorState;
    MapCellAttributes fallback;
    explicit TerrainMapView(std::shared_ptr<const PreparedTerrainMap>);
    MapFloorHeightWorld world();
    const MapCellInput& coordinate(Coord);
    const MapCellAttributes& cell(MapInputPosition);
    int floor(Coord);
    int relative(Coord);
    // Optional validation is outside recovered query tracing.
    GroundDriveProcessServices movementServices(const std::function<void(const MapCellInput&)>& check={});
};
}
