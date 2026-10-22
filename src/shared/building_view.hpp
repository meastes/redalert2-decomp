// A view of BuildingClass for BuildingType.cpp: only the constructor that
// BuildingTypeClass slot 35 calls (0x5E0 bytes). The full class is in
// shared/building.hpp, which BuildingType.cpp cannot include: its techno
// chain pulls in shared/random.hpp, whose static members take compiler
// counter values and renumber the unit's static initializers (the slot 36
// exit thunk is _$E41 in the original). Never include both headers in one
// unit.
#ifndef RA2_BUILDING_VIEW_HPP
#define RA2_BUILDING_VIEW_HPP

#include "shared/building_type.hpp"

class BuildingClass {
public:
    BuildingClass(BuildingTypeClass *type, HouseClass *house);         // 0x00438CE0
    char unknown_000[0x5E0];
};

#endif
