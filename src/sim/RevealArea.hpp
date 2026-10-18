// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "sim/TerrainOccupation.hpp"
#include <cstdint>
#include <functional>
#include <span>

namespace ra2 {
struct RevealAreaCell {
    TerrainCellPoint point;
    std::int8_t level11b=0;
    std::uint32_t flags12c=0,flags140=0;
    int identity=0;
};
struct RevealAreaHouse {
    int identity=0,countryIndex=0;
    std::uint32_t allianceMask=0;
};
struct RevealAreaWorld {
    int mapOriginF0=0,mapExtentF4=0;
    std::span<RevealAreaCell* const> primaryCells,secondaryCells;
    RevealAreaCell* fallback=nullptr;
    std::function<void(char,TerrainCellPoint,int)> query;
    std::function<void(char,TerrainCellPoint)> fallbackStore;
};
struct RevealAreaTables {
    std::span<const std::int32_t> counts;
    std::span<const TerrainCellPoint> offsets,heightOffsets;
};
struct RevealAreaState {
    std::int32_t heightDivisor=0;
    double heightProjectionScale=0.;
    std::uint8_t rules1432=0,rules142b=0;
    RevealAreaHouse* currentHouse=nullptr;
};
struct RevealAreaServices {
    std::function<bool(const RevealAreaHouse&,const RevealAreaHouse&)> housePredicate;
    std::function<double(double)> squareRoot;
    std::function<void(TerrainCellPoint,const RevealAreaHouse&)> fogCell;
    std::function<void(TerrainCellPoint,const RevealAreaHouse&,std::uint32_t)> revealCell;
    std::function<void(char,std::int32_t,std::int32_t,std::int32_t)> trace;
};

// Complete base54A110 parent around supplied House predicate and visibility
// children. Startup CellSpread arrays/scale and all owners are explicit inputs.
void revealArea(Coord,std::int32_t range,RevealAreaHouse*,std::uint32_t trimMode4,
    std::uint32_t unused5,std::uint32_t fogMode6,std::uint32_t heightCheck7,
    std::uint32_t childArgument8,const RevealAreaWorld&,const RevealAreaTables&,
    const RevealAreaState&,const RevealAreaServices&);
}
