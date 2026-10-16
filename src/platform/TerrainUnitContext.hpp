// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "assets/MutableUnitMap.hpp"
#include "assets/PreparedDriveTerrain.hpp"
#include "assets/PreparedUnitAdmission.hpp"
#include "render/Redraw.hpp"
#include "sim/GroundDriveContext.hpp"
namespace ra2 {
// One native Unit on private prepared Cells. Initial actor/House/visibility and
// command/admission policies are host inputs. No original startup or clone claim.
class TerrainUnitContext final:public GroundDriveContext {
    GroundDriveProcessServices supplied_;
    std::unique_ptr<PreparedDriveTerrain> terrain_;
    GroundStateStore admissionDriveStore_;
public:
    std::shared_ptr<MutableUnitMap> map;
    std::unique_ptr<PreparedUnitMembership> unit;
    std::unique_ptr<PreparedUnitAdmission> admission;
    RedrawState redraw{2,255,0,true};
    TerrainUnitContext(std::shared_ptr<MutableUnitMap>,GroundDriveProcessServices,
        const GroundDriveProcessState& initial={},const GroundStateStore& actorStore={},
        const PreparedMembershipStore& store={},const PreparedUnitMembership::Query& query={});
    TerrainUnitContext(const TerrainUnitContext&)=delete;
    TerrainUnitContext& operator=(const TerrainUnitContext&)=delete;
    TerrainUnitContext(TerrainUnitContext&&)=delete;
    TerrainUnitContext& operator=(TerrainUnitContext&&)=delete;
    std::unique_ptr<GroundDriveContext> clone()const override;
    void enableAdmission(PreparedUnitAdmissionInputs={},const PreparedUnitMembership::Query& = {},
        const PreparedUnitAdmission::Decision& = {},const GroundStateStore& driveStore={});
    bool process(const DriveData&,int speed,int tick,int padding,
        const GroundStateStore& actorStore={},const GroundStateStore& rampStore={}) override;
};
}
