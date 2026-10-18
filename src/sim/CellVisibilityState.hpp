// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "sim/TerrainOccupation.hpp"
#include <cstdint>

namespace ra2 {
// One mutable logical Cell record shared by mask calculation, ordinary
// visibility change and resident discovery composition.
struct CellVisibilityState {
    TerrainCellPoint point;
    std::uint8_t primary120=0,secondary121=0;
    std::uint32_t flags12c=0;
    std::int32_t counter130=0,maximum134=0;
    std::uint8_t redraw138=0;
    std::uint32_t flags140=0;
    int identity=0;
    std::int8_t level11b=0;
    int primaryResident=-1,elevatedResident=-1;
};
}
