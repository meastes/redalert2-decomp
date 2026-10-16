// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "sim/UnitAdmission.hpp"
namespace ra2 {
// Supplied actor fields, in addition to UnitAdmissionWorld's canonical records.
struct UnitNextCellActor {Coord location{};std::uint8_t bridge79=0;};
// Unit +4B8 early paths: unpromoted noncrusher, or warning mode with no
// low-five occupation bits in the selected layer. Target lookup and bridge
// classification still execute before the type/ability test. Initial records
// and unpromoted state are supplied, not recovered construction. Warning
// delivery, crushing/list traversal and runtime integration remain excluded.
void ordinaryUnitNextCell(int mover,const UnitNextCellActor&,TerrainCellPoint target,
    std::uint8_t warning,UnitAdmissionWorld&);
}
