// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "render/Composition.hpp"
#include <functional>

namespace ra2 {
struct BuildingFrameFields {
    const std::uint8_t& onMap7d;
    const std::uint8_t& redraw75;
    const std::uint8_t& marked74;
    std::function<Coord()> coordinatesA8;
    // Read-only diagnostic observer; not an original effect service.
    std::function<void(int,std::uint8_t)> read;
};
struct BuildingFrameRegistry {
    // Both count and backing are live. at() returns synchronous borrowed fields
    // with a lifetime covering the coordinate call. Duplicates retain identity;
    // no snapshot, ownership transfer or null-slot skip is implied.
    std::function<std::int32_t()> count;
    std::function<BuildingFrameFields(std::int32_t)> at;
};
// Complete6AA180, before frame phase dispatch. Projection is wrapped32 and
// inclusive at all four edges. The first accepted building returns immediately.
bool buildingRedrawInFrame(PixelPoint origin,PixelRect viewport,double heightScale,
                          const BuildingFrameRegistry&);
}
