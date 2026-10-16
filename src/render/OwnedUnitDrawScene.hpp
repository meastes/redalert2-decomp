// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "assets/OwnedUnitDrawingMap.hpp"
#include "sim/GroundDriveProcess.hpp"
namespace ra2 {
// Explicit borrowed boundary; the renderer does not know the platform owner.
// This bounded scene supplies one common HTNK type and House for both actors.
// Initial type/House association and traversal/selection remain host policies.
struct OwnedUnitDrawActor {
    int id;
    const GroundDriveProcessState& state;
    const Facing& turret;
};
struct OwnedUnitDrawScene {
    OwnedUnitDrawingMap& map;
    std::span<const OwnedUnitDrawActor> actors;
    int selected=-1;
};
}
