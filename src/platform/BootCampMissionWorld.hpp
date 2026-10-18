// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "assets/MissionDefinition.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>

namespace ra2 {
// Stable application-owned records for the first Day1 discovery objective.
// Construction binds supplied mission definitions to recovered mission kernels;
// it does not recover scenario startup or execute unrecovered action effects.
class BootCampMissionWorld {
public:
    struct State {
        std::int32_t tagInstances=0,deferred=0;
        bool triggerDestroyed=false,tagFreed=false,triggerFreed=false;
        std::size_t taggedStructures=0;
        std::array<std::int32_t,4> registryCounts{};
    };
    using ActionEffects=std::function<std::uint8_t(const MissionActionDefinition&)>;
private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
public:
    BootCampMissionWorld(const MissionDefinition&,const Ini&,const std::int32_t& frame);
    ~BootCampMissionWorld();
    BootCampMissionWorld(const BootCampMissionWorld&)=delete;
    BootCampMissionWorld& operator=(const BootCampMissionWorld&)=delete;
    void actionEffects(ActionEffects);
    bool discoverStructure(int actorKey);
    void drainDeferred();
    State state() const;
};
}
