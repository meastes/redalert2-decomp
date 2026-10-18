// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "assets/MissionDefinition.hpp"
#include "sim/MissionEvent.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>
#include <string>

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
        // 0922D5DC, 0922D40C, 08FABE0C and 09CA94AC, in that order.
        std::array<std::uint8_t,4> controlledEnabled{};
        std::array<MissionEventTimer,4> controlledTimers{};
        std::array<std::int32_t,4> controlledPadding{};
        // Action11 orchestration is recovered. The color token and localization
        // payload remain supplied until their named children are reconstructed.
        std::size_t textRequests=0;
        std::string textKey;
        std::int32_t textColorSelector=0,suppliedTextColor=0,textStyle=0;
        std::uint32_t textDuration=0;
    };
    using ActionEffects=std::function<std::uint8_t(const MissionActionDefinition&)>;
private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
public:
    BootCampMissionWorld(const MissionDefinition&,const Ini& map,const Ini& rules,const std::int32_t& frame);
    ~BootCampMissionWorld();
    BootCampMissionWorld(const BootCampMissionWorld&)=delete;
    BootCampMissionWorld& operator=(const BootCampMissionWorld&)=delete;
    void actionEffects(ActionEffects);
    bool discoverStructure(int actorKey);
    void drainDeferred();
    State state() const;
};
}
