// HouseClass (stand-in): only the members the recovered units use; names
// are hypotheses. The player's house is the pointer at 0x00A35DB4.
#ifndef RA2_SHARED_HOUSE_HPP
#define RA2_SHARED_HOUSE_HPP

#ifndef VECTOR_IMPLEMENT_ALL
#define VECTOR_IMPLEMENT_ALL
#endif
#include "shared/vector_class.hpp"

class TechnoTypeClass;
struct UnknownBuilding;                 // shared/power.hpp (BuildingClass stand-in)

// The layout is padded from +0x000 (no AbstractClass base declared here, so
// the screen units can use it without shared/abstract.hpp).
class HouseClass {
public:
    // Index in Houses of the house with this name, or -1 (0x004F5B40).
    static int __fastcall Find_Index(char const *name);
    float Cost_Multiplier(TechnoTypeClass const *type);    // 0x004F5960
    bool Unknown_004F52B0();                               // 0x004F52B0 (TechnoClass slots 24, 38, 39, 80)
    bool Unknown_004F52F0();                               // 0x004F52F0

    char unknown_000[0x30];
    int ArrayIndex;                     // +0x030 index in Houses (bit in house masks; TechnoClass::Owner)
    char unknown_034[0x68 - 0x34];
    DynamicVectorClass<UnknownBuilding *> Buildings;    // +0x068 (PowerClass help text; Vector +0x6C, ActiveCount +0x78)
    char unknown_080[0x130 - 0x80];
    int unknown_130;                    // +0x130 (TechnoClass constructor)
    char unknown_134[0x206 - 0x134];
    bool unknown_206;                   // +0x206 (Get_Cameo_Data: infantry alt cameo)
    bool unknown_207;                   // +0x207 (Get_Cameo_Data: unit alt cameo)
    char unknown_208[0x52D0 - 0x208];
    int PowerOutput;                    // +0x52D0 (power bar help text; hypothesis)
    int PowerDrain;                     // +0x52D4
    char unknown_52d8[0x15EE0 - 0x52D8];
    char Name[1];                       // +0x15EE0 the house's name (length not recovered)
};

extern DynamicVectorClass<HouseClass *> Houses;             // 0x00A32298

// The player's house (0x00A35DB4).
extern HouseClass *unknown_player_a35db4;

#endif
