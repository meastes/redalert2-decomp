// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "assets/MapCellAttributes.hpp"
#include "assets/TileSweep.hpp"

namespace ra2 {
struct MapPreparationCell {
    MapCellAttributes attributes;
    std::uint32_t field30 = 0;
    bool attachedTag = false;
};
enum class MapPreparationField {Field30, Flags};
struct MapPreparationServices {
    // Lighting remains in the presentation layer. Recalculation may nest the
    // recovered LAT/passability children using the evolving shared map state.
    std::function<void(int)> initializeLighting;
    std::function<void(int, int)> recalculate;
    std::function<void(int, MapPreparationField, std::uint32_t)> store;
    std::function<void(int)> visit; // Both passes, including each terminal -1.
};
// Complete ordinary cell-preparation parent: no preexisting transient actors,
// attached tags or overlays/resources/walls. Those branches are refused rather
// than supplying replacement behavior. Pointer-table/storage construction and
// child services remain explicit; the helper is independent of SDL/rendering.
TileSweepCursor prepareMapCells(int width, std::span<const int> slots,
    std::span<MapPreparationCell> cells, const MapPreparationServices&);
}
