// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "assets/MutableUnitMap.hpp"
#include "assets/PreparedDriveTerrain.hpp"
#include "render/Redraw.hpp"
#include "sim/GroundDriveContext.hpp"
namespace ra2 {
// One native Unit on private prepared Cells. Initial actor/House/visibility and
// command/admission policies are host inputs. No original startup or clone claim.
class TerrainUnitContext final:public GroundDriveContext {
    GroundDriveProcessServices supplied_;
    std::unique_ptr<PreparedDriveTerrain> terrain_;
public:
    std::shared_ptr<MutableUnitMap> map;
    std::unique_ptr<PreparedUnitMembership> unit;
    RedrawState redraw{2,255,0,true};
    TerrainUnitContext(std::shared_ptr<MutableUnitMap>,GroundDriveProcessServices,
        const GroundDriveProcessState& initial={},const GroundStateStore& actorStore={},
        const PreparedMembershipStore& store={},const PreparedUnitMembership::Query& query={});
    std::unique_ptr<GroundDriveContext> clone()const override;
};
}
