// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "render/Renderer.hpp"
namespace ra2 {
// Bounded host preparation/placement around recovered kernels. No SDL dependency
// here: native integration diagnostics exercise exactly the same application bind.
void prepareTerrainAssets(GameAssets&);
std::optional<Position> terrainPick(const GameAssets&,const Renderer&,double x,double y);
Simulation terrainSimulation(const GameAssets&,Position,int heading=0);
}
