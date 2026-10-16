// SPDX-License-Identifier: GPL-3.0-or-later
#include "platform/TerrainScenario.hpp"
#include "assets/PreparedData.hpp"
#include "render/RampGeometry.hpp"
#include <cmath>
namespace ra2 {
void prepareTerrainAssets(GameAssets& assets){
    const auto geometry=stockRampGeometry(assets.renderData,assets.rasterData,assets.driveData->directionsToTargets,
        readRampGeometryData(readFile(preparedDataPath(assets.engineDataSource,"ramp-geometry-data.bin")),assets.engineDataSource));
    assets.prepareTerrainMap(geometry.levelHeight,geometry.quadrupleHeight);
}
std::optional<Position> terrainPick(const GameAssets& assets,const Renderer& renderer,double x,double y){
    if(!assets.preparedTerrain)throw std::invalid_argument("Terrain picking requires prepared Cells");
    TerrainMapView terrain(assets.preparedTerrain);double nearest=30*renderer.camera.zoom;std::optional<Position> result;
    // Host input policy: nearest projected Cell center at its actual center floor.
    // This is not the original tactical picking or an occlusion/selection model.
    for(const auto& c:assets.map.cells){const auto at=cellCenter(c.x,c.y);const auto point=renderer.project(c.x+.5,c.y+.5,terrain.floor(at)/104.0);
        const double distance=std::abs(point.x-x)+2*std::abs(point.y-y);
        if(distance<nearest){nearest=distance;result=Position{c.x+.5,c.y+.5};}}
    return result;
}
Simulation terrainSimulation(const GameAssets& assets,Position at,int heading){
    if(!assets.preparedTerrain)throw std::invalid_argument("Prepare terrain before creating its Unit");
    const auto* cell=assets.cell(int(at.x),int(at.y));if(!cell)throw std::invalid_argument("Terrain Unit outside prepared map");
    Simulation sim(at,cell->z,assets.rot,assets.speed,assets.driveData,assets.passive);sim.drive.body.setCurrent(std::uint16_t(heading),0);
    sim.drive.turret.setCurrent(std::uint16_t(heading),0);
    sim.enableGround([&assets]{
        const auto map=assets.preparedTerrain;auto view=std::make_shared<TerrainMapView>(map);
        auto services=view->movementServices([map](const MapCellInput& c){
            const auto* a=map->find(c.position.x,c.position.y);
            if(!a||&a->input!=&c||a->overlay!=-1||c.tube!=-1||c.slope>20||(c.flags&0x100u))
                throw UnsupportedGroundRoute("Terrain movement refuses missing, overlay, tube or bridge Cells");
        });
        // Retain the view through a required callback; all terrain callbacks
        // borrow the same canonical records, fallback and lazy state.
        const auto lookup=services.cell;services.cell=[view,lookup](Coord p){return lookup(p);};
        services.squareRoot=[&assets](double n){return tableSqrt(assets.renderData,n);};return services;
    });
    return sim;
}
}
