// void BuildingClass::unknown_slot79(int arg1) (0x00452060)
// A non-zero argument sets unknown_75; then the techno's slot 79. The
// building's animations (unknown_454) take the slot 115 value and the
// slot 254 value for its cell's +0x10A (adjusted by 0x006D86F0 when slot
// 203 holds; also kept in unknown_5c4) when their type has +0x318 set, and
// all of them take the building's layer (unknown_5bd, 0x10 instead of 0xF
// when slot 25 answers 5) after each animation and once more at the end.
#include "shared/building.hpp"
// @ref ?unknown_slot79@TechnoClass@@UAEXH@Z=006c7440
// @ref ?unknown_6d86f0@TechnoClass@@QAEHH@Z=006d86f0

// The members of a building animation this slot writes (a view of AnimClass).
struct UnknownBuildingAnimType {
    char unknown_000[0x318];
    bool unknown_318;                       // +0x318
};
struct UnknownBuildingAnim {
    char unknown_000[0xB0];
    UnknownBuildingAnimType *Type;          // +0xB0
    char unknown_0b4[0xBC - 0xB4];
    int unknown_bc;                         // +0xBC
    char unknown_0c0[0xE4 - 0xC0];
    int unknown_e4;                         // +0xE4
    char unknown_0e8[0x158 - 0xE8];
    char unknown_158;                       // +0x158 (layer)
};
// The cell slot 105 returns (+0x10A).
struct UnknownBuildingSlot105 {
    char unknown_000[0x10A];
    short unknown_10a;                      // +0x10A
};

#define SET_ANIM_LAYERS() \
    { \
        int layer = unknown_5bd; \
        if (layer == 0xF && unknown_slot25(false, 0) == 5) { \
            layer = 0x10; \
        } \
        for (int anim = 0; anim < 18; anim++) { \
            if (unknown_454[anim] != 0) { \
                ((UnknownBuildingAnim *)unknown_454[anim])->unknown_158 = layer; \
            } \
        } \
    }

void BuildingClass::unknown_slot79(int arg1)
{
    if (arg1 != 0) {
        unknown_75 = true;
    }
    TechnoClass::unknown_slot79(arg1);
    int value = unknown_slot115();
    int height = ((UnknownBuildingSlot105 *)unknown_slot105())->unknown_10a;
    int level = unknown_slot254(height);
    if (unknown_slot203()) {
        level = unknown_6d86f0(level);
    }
    unknown_5c4 = level;
    int frame = (unsigned short)level;
    for (int index = 0; index < 18; index++) {
        UnknownBuildingAnim *anim = (UnknownBuildingAnim *)unknown_454[index];
        if (anim != 0) {
            if (anim->Type != 0 && anim->Type->unknown_318) {
                anim->unknown_bc = value;
                anim->unknown_e4 = frame;
            }
            SET_ANIM_LAYERS()
        }
    }
    SET_ANIM_LAYERS()
}
