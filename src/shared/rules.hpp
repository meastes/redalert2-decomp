// RulesClass: the game rules (rules.ini) object. The name is Westwood's;
// there is no RTTI for it (the class has no virtual functions). The pointer
// at 0x00839848 is set at 0x00511714 from `new` of 0x14C0 bytes constructed
// by 0x00640B80 (7768 bytes; no vtable store). Formerly three views of the
// same object: shared/object.hpp's UnknownRules839848, shared/radsite.hpp's
// RadSiteRules and UnknownRulesView_004f3120 (0x004F3120). Field names are
// hypotheses (unknown_ names keep their offsets) unless stated.
#ifndef RA2_SHARED_RULES_HPP
#define RA2_SHARED_RULES_HPP

#include "shared/vector_class.hpp"

class AircraftTypeClass;
class AnimTypeClass;
class BuildingTypeClass;
class ObjectClass;
class ObjectTypeClass;
class ParticleSystemTypeClass;
class TechnoTypeClass;
class WarheadTypeClass;

class UnknownRulesThemeView {
public:
    void __fastcall Unknown_0053D820();   // 0x0053D820 (fastcall: RadarClass 0x00633C40 tail-jumps to it)
};

class RulesClass {
public:
    UnknownRulesThemeView *unknown_000;   // +0x000 (radar: made current, 0x0053D820, after a restore)
    UnknownRulesThemeView *unknown_004;   // +0x004 (radar mode-4 update)
    char unknown_008[0x20 - 0x8];
    double             unknown_20;   // +0x20 a speed scale (Tunnel.cpp; hypothesis)
    char unknown_028[0x50 - 0x28];
    int                unknown_50;   // +0x50 a direction (AircraftClass::Landing_Direction)
    char unknown_054[0x98 - 0x54];
    int                unknown_98;   // +0x98 (0x004F3120: a slot readiness count)
    AnimTypeClass * unknown_09c;   // +0x9C (a falling-aircraft smoke animation; AircraftClass::AI)
    char unknown_0a0[0xB8 - 0xA0];
    double             unknown_b8;   // +0xB8 AI trigger weight bonus on success (AITriggerType 0x0041DFB0; hypothesis)
    double             unknown_c0;   // +0xC0 AI trigger weight change on failure (0x0041E070; hypothesis)
    double             unknown_c8;   // +0xC8 AI trigger failure scale (0x0041E070; hypothesis)
    char unknown_0d0[0xD4 - 0xD0];
    int                unknown_d4;   // +0xD4 vein nodes per veinhole monster (VeinholeMonsterClass)
    char unknown_0d8[0xE4 - 0xD8];
    int                unknown_e4;   // +0xE4 vein damage (AnimClass 0x00422F50)
    char unknown_0e8[0xEC - 0xE8];
    int                unknown_ec;   // +0xEC a sight range (AircraftClass slot 70)
    class OverlayTypeClass *unknown_f0;   // +0xF0 (OverlayClass slot 71: an overlay type placed without a house; hypothesis)
    class OverlayTypeClass *unknown_f4;   // +0xF4
    class OverlayTypeClass *unknown_f8;   // +0xF8
    char unknown_0fc[0x16C - 0xFC];
    int                unknown_16c;   // +0x16C a sound (Tunnel.cpp: a unit surfaces)
    char unknown_170[0x180 - 0x170];
    int                unknown_180;   // +0x180 sound: sidebar shown/hidden (SidebarClass::AI; hypothesis)
    int                unknown_184;   // +0x184
    int                unknown_188;   // +0x188 sound: sidebar tab/scroll click (SidebarClass::AI)
    int                unknown_18c;   // +0x18C sound: the tab bar opens (TabClass::AI)
    int                unknown_190;   // +0x190 sound: the tab bar closes (TabClass::AI)
    char unknown_194[0x1BC - 0x194];
    int                unknown_1bc;   // +0x1BC a sound (TechnoClass slot 233 plays it for buildings)
    char unknown_1c0[0x1CC - 0x1C0];
    int                unknown_1cc;   // +0x1CC a sound: planning mode starts (Planning.cpp; hypothesis)
    int                unknown_1d0;   // +0x1D0 a sound: a planned order is taken (Planning.cpp; hypothesis)
    char unknown_1d4[0x1D8 - 0x1D4];
    int                unknown_1d8;   // +0x1D8 a sound: planning mode ends (Planning.cpp; hypothesis)
    char unknown_1dc[0x200 - 0x1DC];
    int                unknown_200;   // +0x200 a sound: a unit starts sinking (FootClass::AI; hypothesis)
    char unknown_204[0x228 - 0x204];
    AnimTypeClass * unknown_228;   // +0x228 an animation (Tunnel.cpp: dust where a unit digs in or out)
    char unknown_22c[0x2A8 - 0x22C];
    AnimTypeClass * unknown_2a8;   // +0x2A8 (a damaged-aircraft animation every 24 frames; AircraftClass::AI)
    char unknown_2ac[0x368 - 0x2AC];
    int                unknown_368;   // +0x368 jumpjet turn rate (Loco; hypothesis)
    char unknown_36c[0x378 - 0x36C];
    int                unknown_378;   // +0x378
    char unknown_37c[0x434 - 0x37C];
    AircraftTypeClass *unknown_434;   // +0x434 an aircraft type (Aircraft.cpp slots 20/21)
    char unknown_438[0x464 - 0x438];
    AircraftTypeClass *unknown_464;   // +0x464 an aircraft type (Aircraft.cpp slots 20/21)
    int                unknown_468;   // +0x468 a distance (Aircraft.cpp slots 146/147)
    char unknown_46c[0x488 - 0x46C];
    int                unknown_488;   // +0x488 tiberium chain-reaction damage (AnimClass 0x004226D0; hypothesis)
    char unknown_48c[0x4E8 - 0x48C];
    int                unknown_4e8;   // +0x4E8 (UnitClass 0x006FD3A0: a strength threshold for the death shake)
    char unknown_4ec[0x548 - 0x4EC];
    int                unknown_548;   // +0x548 cloak stage count (TechnoClass slot 252)
    char unknown_54c[0x598 - 0x54C];
    double             unknown_598;   // +0x598 a veteran speed factor (FootClass slot 303; hypothesis)
    double             unknown_5a0;   // +0x5A0 sight factor for the veteran/elite sight ability (TechnoClass slot 70; 0 = none)
    char unknown_5a8[0x5C0 - 0x5A8];
    int                unknown_5c0;   // +0x5C0 a sound (TechnoClass slots 252/253)
    int                unknown_5c4;   // +0x5C4 a sound (FootClass slot 98 plays it when a unit is sold)
    char unknown_5c8[0x610 - 0x5C8];
    int                unknown_610;   // +0x610 sound: radar activates (RadarClass 0x00632F30)
    int                unknown_614;   // +0x614 sound: radar deactivates
    int                unknown_618;   // +0x618
    char unknown_61c[0x620 - 0x61C];
    int                unknown_620;   // +0x620 sound: sidebar scroll refused (SidebarClass::AI)
    char unknown_624[0x62C - 0x624];
    int                unknown_62c;   // +0x62C sound: repair toggled (BuildingClass slot 97/98)
    char unknown_630[0x640 - 0x630];
    int                unknown_640;   // +0x640 a sound (UICmnds.cpp 0x006F5BC0)
    int                unknown_644;   // +0x644 a sound (UICmnds.cpp 0x006F5B10)
    int                unknown_648;   // +0x648 a sound (UICmnds.cpp 0x006F5D10: the group command refused)
    char unknown_64c[0x6B0 - 0x64C];
    int                unknown_6b0;   // +0x6B0 search light: far range (BuildingLightClass 0x00434610; hypothesis)
    int                unknown_6b4;   // +0x6B4 search light: near range
    char unknown_6b8[0x6D0 - 0x6B8];
    int                unknown_6d0;   // +0x6D0 search light: base value (0x00434530)
    int                unknown_6d4;   // +0x6D4 wind direction (0..7; Particle.cpp)
    char unknown_6d8[0x6DC - 0x6D8];
    int                unknown_6dc;   // +0x6DC default flight level (TechnoType slot 47)
    char unknown_6e0[0x778 - 0x6E0];
    BuildingTypeClass *unknown_778;   // +0x778 a building type (AircraftClass slot 28)
    BuildingTypeClass *unknown_77c;   // +0x77C (BuildingClass slot 52: a type whose X neighbours are refreshed)
    BuildingTypeClass *unknown_780;   // +0x780 (Y neighbours)
    BuildingTypeClass *unknown_784;   // +0x784 (X neighbours)
    BuildingTypeClass *unknown_788;   // +0x788 (Y neighbours)
    BuildingTypeClass *unknown_78c;   // +0x78C (the surrounding cells' wall overlays)
    char unknown_790[0x7BC - 0x790];
    BuildingTypeClass *unknown_7bc;   // +0x7BC a building type (BuildingClass 0x0044D530: powering it down tells the house)
    char unknown_7c0[0x7C8 - 0x7C0];
    DynamicVectorClass<BuildingTypeClass *> unknown_7c8;   // +0x7C8 building types a deployed unit may become (UnitClass slot 132; hypothesis: BuildConst)
    char unknown_7e0[0x9EC - 0x7E0];
    DynamicVectorClass<ObjectClass *> unknown_9ec;   // +0x9EC objects a VehicleThief may always take (InfantryClass slot 28; element type hypothesis)
    char unknown_a04[0xA0C - 0xA04];
    TechnoTypeClass ** unknown_a0c;   // +0xA0C a list's storage (harvester types; BuildingType)
    char unknown_a10[0xA44 - 0xA10];
    AnimTypeClass **unknown_a44;   // +0xA44 animations (Terrain slot 88 picks one of the first two at random; hypothesis: a vector's storage)
    char unknown_a48[0xA74 - 0xA48];
    AnimTypeClass *    unknown_a74;   // +0xA74 the move-flash animation type (FootClass slot 77; hypothesis)
    AnimTypeClass *    unknown_a78;   // +0xA78 an animation for kind 8 placed by ObjectClass slot 56
    AnimTypeClass *    unknown_a7c;   // +0xA7C an animation for the other kinds (ObjectClass slot 56, 0x4B above)
    char unknown_a80[0xB6C - 0xA80];
    ObjectTypeClass *  unknown_b6c;   // +0xB6C (InfantryClass slot 256, house +0x130 clear)
    ObjectTypeClass *  unknown_b70;   // +0xB70 (InfantryClass slot 256, house +0x130 set)
    char unknown_b74[0xB80 - 0xB74];
    float              unknown_b80;   // +0xB80 the recharge fraction AI triggers wait for (AITriggerType conditions)
    char unknown_b84[0xBE8 - 0xB84];
    int                unknown_be8;   // +0xBE8 TechnoClass slot 168
    int                unknown_bec;   // +0xBEC (Building)
    char unknown_bf0[0xC24 - 0xBF0];
    int *              unknown_c24;   // +0xC24 per-difficulty Infantry deployment delay (00507F70)
    char unknown_c28[0xC44 - 0xC28];
    int                unknown_c44;   // +0xC44 (TechnoClass slot 184: the default crew)
    int                unknown_c48;   // +0xC48 BuildingClass slot 184
    char unknown_c4c[0xC50 - 0xC4C];
    int                unknown_c50;   // +0xC50 (slot 184: crew for house +0x130 = 0)
    int                unknown_c54;   // +0xC54 (slot 184: crew for house +0x130 = 1)
    char unknown_c58[0xC60 - 0xC58];
    WarheadTypeClass * unknown_c60;   // +0xC60 (AnimClass 0x00422BA0)
    char unknown_c64[0xC74 - 0xC64];
    WarheadTypeClass * unknown_c74;   // +0xC74 the warhead that kills a defeated house's units (House.cpp; hypothesis)
    char unknown_c78[0xCAC - 0xC78];
    WarheadTypeClass * unknown_cac;   // +0xCAC a warhead (AircraftClass slot 86)
    WarheadTypeClass * unknown_cb0;   // +0xCB0 the veins' warhead (AnimClass 0x00422F50)
    ObjectTypeClass *  unknown_cb4;   // +0xCB4 the veinhole monster's type (VeinholeMonsterClass slot 33)
    char unknown_cb8[0xCE0 - 0xCB8];
    ParticleSystemTypeClass *unknown_ce0; // +0xCE0 particle system created by EBolt setup
    char unknown_ce4[0xCF4 - 0xCE4];
    ParticleSystemTypeClass *unknown_cf4;   // +0xCF4 the particle system that warhead makes
    char unknown_cf8[0xD00 - 0xCF8];
    double             unknown_d00;   // +0xD00 default MyEffectivenessCoefficient (TechnoType Read_INI)
    double             unknown_d08;   // +0xD08 default TargetEffectivenessCoefficient
    double             unknown_d10;   // +0xD10 default TargetSpecialThreatCoefficient
    double             unknown_d18;   // +0xD18 default TargetStrengthCoefficient
    double             unknown_d20;   // +0xD20 default TargetDistanceCoefficient
    char unknown_d28[0xE1C - 0xD28];
    int                unknown_e1c;   // +0xE1C default terrain strength (TerrainTypeClass::Read_INI)
    char unknown_e20[0xE28 - 0xE20];
    double             unknown_e28;   // +0xE28 minutes (TeamClass script handler 0x006BB0F0: how often a team re-aims, times 900 frames; hypothesis)
    char unknown_e30[0xFFC - 0xE30];
    int *              unknown_ffc;   // +0xFFC per-difficulty minimum (indexed by the house's unknown_c8; AITriggerType 0x0041C990)
    char unknown_1000[0x10A8 - 0x1000];
    int                unknown_10a8;   // +0x10A8 (UnitClass slot 261: compared with the house +0x194)
    char unknown_10ac[0x10B0 - 0x10AC];
    int                unknown_10b0;   // +0x10B0 (UnitClass 0x00707170: a minimum house value)
    char unknown_10b4[0x10B8 - 0x10B4];
    int                unknown_10b8;   // +0x10B8 (TechnoClass slot 90: compared with the house +0x194)
    char unknown_10bc[0x111D - 0x10BC];
    bool               unknown_111d;   // +0x111D computers ally against the humans (House.cpp; hypothesis)
    char unknown_111e[0x1150 - 0x111E];
    double             unknown_1150;   // +0x1150 minutes (TeamClass 0x006BA8E0: a team's leaving timer, times 900 frames; hypothesis)
    char unknown_1158[0x1160 - 0x1158];
    int                unknown_1160;   // +0x1160 BuildingClass slot 172
    int                unknown_1164;   // +0x1164 BuildingClass slot 172, owner index 1
    char unknown_1168[0x1178 - 0x1168];
    double             unknown_1178;   // +0x1178 buildup time in minutes (BuildingType slot 48; hypothesis)
    int                unknown_1180;   // +0x1180 (UnitClass 0x007013A0: a harvesting pause in frames)
    char unknown_1184[0x1190 - 0x1184];
    int                unknown_1190;   // +0x1190 damage (AnimClass 0x00422BA0)
    char unknown_1194[0x11E2 - 0x1194];
    bool               unknown_11e2;   // +0x11E2 first of a per-difficulty flag, stride 0x50 (indexed by the house's +0xC8; TechnoClass slot 90)
    char unknown_11e3[0x1320 - 0x11E3];
    int                unknown_1320;   // +0x1320 WeaponTypeClass speed default; hypothesis
    int                unknown_1324;   // +0x1324 height per level step (TechnoClass slot 70: Z / this * 10)
    int                unknown_1328;   // +0x1328 Infantry firing range threshold (00507530)
    char unknown_132c[0x1334 - 0x132C];
    int                unknown_1334;   // +0x1334 repair step (TechnoType slots 44, 45; hypothesis)
    double             unknown_1338;   // +0x1338 repair cost factor (slot 44; hypothesis)
    int                unknown_1340;   // +0x1340 InfantryType repair step (slot 45)
    char unknown_1344[0x1348 - 0x1344];
    double             unknown_1348;   // +0x1348 self-heal interval in minutes (TechnoClass slot 157)
    char unknown_1350[0x1360 - 0x1350];
    double             unknown_1360;   // +0x1360
    double             unknown_1368;   // +0x1368 health-ratio thresholds (hypothesis: the condition yellow/red values)
    double             unknown_1370;   // +0x1370
    char unknown_1378[0x1380 - 0x1378];
    int                unknown_1380;   // +0x1380 how far a unit outside a team may stray when pathing (FootClass 0x004C3000; hypothesis)
    int                unknown_1384;   // +0x1384 (TeamClass 0x006BE6A0: a distance for team scripts; hypothesis)
    int                unknown_1388;   // +0x1388 (TeamClass 0x006BE6A0)
    char unknown_138c[0x1390 - 0x138C];
    int                unknown_1390;   // +0x1390 a distance (UnitClass slot 304: crush range; hypothesis)
    char unknown_1394[0x139C - 0x1394];
    int                unknown_139c;   // +0x139C a scatter distance (BulletClass slot 118: twice it bounds a flak bullet's random miss; hypothesis: BallisticScatter)
    double             unknown_13a0;   // +0x13A0 refund factor (TechnoType slot 46; hypothesis)
    int                unknown_13a8;   // +0x13A8 damage (InfantryClass slot 93: a C4 charge)
    char unknown_13ac[0x13B0 - 0x13AC];
    double             unknown_13b0;   // +0x13B0 cost factor (TechnoType slot 34)
    double             unknown_13b8;   // +0x13B8 C4 delay in minutes (InfantryClass slot 93; hypothesis)
    char unknown_13c0[0x13C8 - 0x13C0];
    double             unknown_13c8;   // +0x13C8 minutes to wait after a failed path (FootClass 0x004C3000)
    int                unknown_13d0;   // +0x13D0 frames of the movement timer (FootClass slot 260)
    char unknown_13d4[0x13E8 - 0x13D4];
    int                unknown_13e8;   // +0x13E8 (TeamClass script handler 0x006BC460)
    char unknown_13ec[0x140C - 0x13EC];
    int unknown_140c; // +140C signed random threshold (Wave damage)
    int                unknown_1410;   // +0x1410 silo storage (House.cpp; BuildingType slot 29 weeder)
    char unknown_1414[0x1429 - 0x1414];
    bool               unknown_1429;   // +0x1429 (UnitClass 0x006FD3A0)
    char unknown_142a;
    bool               unknown_142b;   // +0x142B (DisplayClass 0x0049E110/0x0049E000: allied buildings too)
    bool               unknown_142c;   // +0x142C BuildingType slots 33/43: no harvester discount
    bool               unknown_142d;   // +0x142D (TechnoClass slot 208: any weapon may target kind 36)
    char unknown_142e;
    bool               unknown_142f;   // +0x142F (UnitClass 0x00707170)
    char unknown_1430;
    bool               unknown_1431;   // +0x1431 (InfantryClass slot 87: scatter freely)
    char unknown_1432[0x1437 - 0x1432];
    bool               unknown_1437;   // +0x1437 AI triggers wait for the minimum (AITriggerType 0x0041C990; hypothesis)
    AnimTypeClass *unknown_1438; // +1438 EMPulse animation, observed 004B4E30
    float              unknown_143c;   // +0x143C an Engineer captures a building above this health ratio (InfantryClass slot 28)
    char unknown_1440[0x1448 - 0x1440];
    int                RadDurationMultiple;   // +0x1448 (RadSiteClass; hypothesis)
    int                unknown_144c;   // +0x144C frames between tiberium damage checks (FootClass::AI; hypothesis)
    char unknown_1450[0x1454 - 0x1450];
    int                RadLevelDelay;   // +0x1454 (RadSiteClass; hypothesis)
    int                RadLightDelay;   // +0x1458 (RadSiteClass; hypothesis)
    char unknown_145c[0x1460 - 0x145C];
    double             unknown_1460;   // +0x1460 tiberium damage factor (FootClass::AI)
    char unknown_1468[0x147C - 0x1468];
    WarheadTypeClass * unknown_147c;   // +0x147C the tiberium damage warhead (FootClass::AI)
    int unknown_1480;                 // +0x1480 (divisor of a height difference; TechnoClass 0x006C4A70)
    int unknown_1484;
    double unknown_1488;              // +0x1488 (scale)
    double unknown_1490;              // +0x1490 (limit)
    bool unknown_1498; // observed condition in wall-transition helper004BBE60
    char unknown_1499[0x14C0 - 0x1499];
};

extern RulesClass *Rules;                       // 0x00839848

#endif
