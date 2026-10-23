// ObjectClass: the base of every map object (Object.cpp, 0x005D22E0-
// 0x005D555B; RTTI vtables 0x007A7498 primary (116 slots), 0x007A747C
// IRTTITypeInfo at +4, 0x007A7474 INoticeSink, 0x007A746C INoticeSource).
//
// Layout (from the constructor 0x005D22E0, destructor 0x005D2530 and Load
// 0x005D4760; names are hypotheses unless stated):
//   +0x00  AbstractClass (0x24; its +0x18 is a pointer swizzled by Load)
//   +0x24  int unknown_24, +0x28 int unknown_28, +0x2C int unknown_2c   0
//   +0x30  ObjectClass *unknown_30 (swizzled; cleared by the destructor)
//   +0x34  void *unknown_34, +0x38 void *unknown_38   (swizzled)
//   +0x3C  UnknownAudioController unknown_3c   (0x14 bytes)
//   +0x50  UnknownAudioController unknown_50
//   +0x64  int unknown_64      -1 (0x005D5520 sets it; -1 resets unknown_50)
//   +0x68  bool unknown_68
//   +0x6C  int Strength (health), +0x70 int unknown_70   0xFF
//   +0x74  bool unknown_74 ("on map"? slots 20/21 test it), +0x75 bool
//   +0x76  bool unknown_76     true
//   +0x77..+0x7C  bool         false
//   +0x7D  bool unknown_7d     true; slot 17 returns !unknown_7d
//   +0x80  int unknown_80      -1
//   +0x84  bool unknown_84, +0x85 bool unknown_85 (true)
//   +0x88  CoordStruct Coord   slot 18 (Center_Coord) returns it
//   +0x94  UnknownObject5394F0 *unknown_94   released by the destructor
//   size 0x98
// Every object is added to four global object lists (0x00A40368, 0x00AC0D60,
// 0x00AC0CB0, 0x00AC0C58) and removed from those and 0x00AC0CD8 when
// destroyed.
#ifndef RA2_SHARED_OBJECT_HPP
#define RA2_SHARED_OBJECT_HPP

#include "shared/abstract_type.hpp"
class HouseClass;
class BuildingClass;
extern HouseClass *unknown_player_a35db4;                 // 0x00A35DB4 the player's house (shared/house.hpp)

class ObjectClass;
class ObjectTypeClass;
class WarheadTypeClass;
class TechnoTypeClass;
class Rect;
class AircraftTypeClass;
class BuildingTypeClass;
class AnimTypeClass;
struct Point2D;
class WarheadTypeClass;
class ParticleSystemTypeClass;
class CellClass;
struct UnknownFacingDir;

// A 0x14-byte member pair of ObjectClass (sound-like controller;
// hypothesis). Methods are out of line in another unit.
class UnknownAudioController {
public:
    void Init();                        // 0x00405BF0 (clears the three words, links 0x00830FAC)
    void Unknown_00405C10();            // 0x00405C10
    void Unknown_00405D50();            // 0x00405D50
    void Unknown_00405FE0();            // 0x00405FE0
    void Unknown_00406070();            // 0x00406070 (VoxelAnimClass destructor, before Unknown_00405C10)

    int unknown_00;
    int unknown_04;
    int unknown_08;
    void *unknown_0c;
    int unknown_10;
};

// The object at +0x34: TagClass (shared/tag.hpp).
#include "shared/tag.hpp"

// Three words cleared together when an object is constructed.
struct UnknownTriple {
    UnknownTriple() : unknown_00(0), unknown_04(0), unknown_08(0) {}
    UnknownTriple(NoInitClass const &noinit) {}
    int unknown_00;
    int unknown_04;
    int unknown_08;
};

// The object at +0x38 (hypothesis: BombClass, whose vtable writers are
// near 0x00435BE0).
class BombClass {
public:
    void Unknown_00435FB0();            // 0x00435FB0

    char unknown_00[0x28];
    HouseClass *unknown_28;             // +0x28 (the planting house; BuildingClass slot 78)
};

class UnknownObject5394F0 {
public:
    void Unknown_005394F0();            // 0x005394F0
};

// Object.cpp's copies of the geometry header statics: the zero coordinate
// unknown_geometry_l (0x00A72F00), unknown_geometry_g (0x00A72F40) and
// unknown_geometry_j (0x00A72F30).

// Objects the rules point at whose 0x0053D820 makes them current
// (0x007DFB34 = this; meaning not recovered).
class UnknownRulesThemeView {
public:
    void Unknown_0053D820();
};

// The rules object (pointer at 0x00839848); fields used by Object.cpp,
// TechnoType.cpp and Techno.cpp.
struct UnknownRules839848 {
    UnknownRulesThemeView *unknown_000;   // +0x000 (radar: made current, 0x0053D820, after a restore)
    UnknownRulesThemeView *unknown_004;   // +0x004 (radar mode-4 update)
    char unknown_008[0x20 - 0x8];
    double             unknown_20;   // +0x20 a speed scale (Tunnel.cpp; hypothesis)
    char unknown_028[0x50 - 0x28];
    int                unknown_50;   // +0x50 a direction (AircraftClass::Landing_Direction)
    char unknown_054[0x9C - 0x54];
    AnimTypeClass * unknown_09c;   // +0x9C (a falling-aircraft smoke animation; AircraftClass::AI)
    char unknown_0a0[0xB8 - 0xA0];
    double             unknown_b8;   // +0xB8 AI trigger weight bonus on success (AITriggerType 0x0041DFB0; hypothesis)
    double             unknown_c0;   // +0xC0 AI trigger weight change on failure (0x0041E070; hypothesis)
    double             unknown_c8;   // +0xC8 AI trigger failure scale (0x0041E070; hypothesis)
    char unknown_0d0[0xE4 - 0xD0];
    int                unknown_e4;   // +0xE4 vein damage (AnimClass 0x00422F50)
    char unknown_0e8[0xEC - 0xE8];
    int                unknown_ec;   // +0xEC a sight range (AircraftClass slot 70)
    char unknown_0f0[0x16C - 0xF0];
    int                unknown_16c;   // +0x16C a sound (Tunnel.cpp: a unit surfaces)
    char unknown_170[0x180 - 0x170];
    int                unknown_180;   // +0x180 sound: sidebar shown/hidden (SidebarClass::AI; hypothesis)
    int                unknown_184;   // +0x184
    int                unknown_188;   // +0x188 sound: sidebar tab/scroll click (SidebarClass::AI)
    char unknown_18c[0x1BC - 0x18C];
    int                unknown_1bc;   // +0x1BC a sound (TechnoClass slot 233 plays it for buildings)
    char unknown_1c0[0x200 - 0x1C0];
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
    char unknown_48c[0x548 - 0x48C];
    int                unknown_548;   // +0x548 cloak stage count (TechnoClass slot 252)
    char unknown_54c[0x598 - 0x54C];
    double             unknown_598;   // +0x598 a veteran speed factor (FootClass slot 303; hypothesis)
    char unknown_5a0[0x5C0 - 0x5A0];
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
    char unknown_790[0x7C8 - 0x790];
    DynamicVectorClass<BuildingTypeClass *> unknown_7c8;   // +0x7C8 building types a deployed unit may become (UnitClass slot 132; hypothesis: BuildConst)
    char unknown_7e0[0x9EC - 0x7E0];
    DynamicVectorClass<ObjectClass *> unknown_9ec;   // +0x9EC objects a VehicleThief may always take (InfantryClass slot 28; element type hypothesis)
    char unknown_a04[0xA0C - 0xA04];
    TechnoTypeClass ** unknown_a0c;   // +0xA0C a list's storage (harvester types; BuildingType)
    char unknown_a10[0xA74 - 0xA10];
    AnimTypeClass *    unknown_a74;   // +0xA74 the move-flash animation type (FootClass slot 77; hypothesis)
    char unknown_a78[0xB6C - 0xA78];
    ObjectTypeClass *  unknown_b6c;   // +0xB6C (InfantryClass slot 256, house +0x130 clear)
    ObjectTypeClass *  unknown_b70;   // +0xB70 (InfantryClass slot 256, house +0x130 set)
    char unknown_b74[0xB80 - 0xB74];
    float              unknown_b80;   // +0xB80 the recharge fraction AI triggers wait for (AITriggerType conditions)
    char unknown_b84[0xBE8 - 0xB84];
    int                unknown_be8;   // +0xBE8 TechnoClass slot 168
    int                unknown_bec;   // +0xBEC (Building)
    char unknown_bf0[0xC44 - 0xBF0];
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
    char unknown_cb8[0xCF4 - 0xCB8];
    ParticleSystemTypeClass *unknown_cf4;   // +0xCF4 the particle system that warhead makes
    char unknown_cf8[0xD00 - 0xCF8];
    double             unknown_d00;   // +0xD00 default MyEffectivenessCoefficient (TechnoType Read_INI)
    double             unknown_d08;   // +0xD08 default TargetEffectivenessCoefficient
    double             unknown_d10;   // +0xD10 default TargetSpecialThreatCoefficient
    double             unknown_d18;   // +0xD18 default TargetStrengthCoefficient
    double             unknown_d20;   // +0xD20 default TargetDistanceCoefficient
    char unknown_d28[0xE1C - 0xD28];
    int                unknown_e1c;   // +0xE1C default terrain strength (TerrainTypeClass::Read_INI)
    char unknown_e20[0xFFC - 0xE20];
    int *              unknown_ffc;   // +0xFFC per-difficulty minimum (indexed by the house's unknown_c8; AITriggerType 0x0041C990)
    char unknown_1000[0x10A8 - 0x1000];
    int                unknown_10a8;   // +0x10A8 (UnitClass slot 261: compared with the house +0x194)
    char unknown_10ac[0x111D - 0x10AC];
    bool               unknown_111d;   // +0x111D computers ally against the humans (House.cpp; hypothesis)
    char unknown_111e[0x1160 - 0x111E];
    int                unknown_1160;   // +0x1160 BuildingClass slot 172
    int                unknown_1164;   // +0x1164 BuildingClass slot 172, owner index 1
    char unknown_1168[0x1178 - 0x1168];
    double             unknown_1178;   // +0x1178 buildup time in minutes (BuildingType slot 48; hypothesis)
    char unknown_1180[0x1190 - 0x1180];
    int                unknown_1190;   // +0x1190 damage (AnimClass 0x00422BA0)
    char unknown_1194[0x1320 - 0x1194];
    int                unknown_1320;   // +0x1320 WeaponTypeClass speed default; hypothesis
    char unknown_1324[0x1334 - 0x1324];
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
    char unknown_1384[0x1390 - 0x1384];
    int                unknown_1390;   // +0x1390 a distance (UnitClass slot 304: crush range; hypothesis)
    char unknown_1394[0x13A0 - 0x1394];
    double             unknown_13a0;   // +0x13A0 refund factor (TechnoType slot 46; hypothesis)
    int                unknown_13a8;   // +0x13A8 damage (InfantryClass slot 93: a C4 charge)
    char unknown_13ac[0x13B0 - 0x13AC];
    double             unknown_13b0;   // +0x13B0 cost factor (TechnoType slot 34)
    double             unknown_13b8;   // +0x13B8 C4 delay in minutes (InfantryClass slot 93; hypothesis)
    char unknown_13c0[0x13C8 - 0x13C0];
    double             unknown_13c8;   // +0x13C8 minutes to wait after a failed path (FootClass 0x004C3000)
    int                unknown_13d0;   // +0x13D0 frames of the movement timer (FootClass slot 260)
    char unknown_13d4[0x1410 - 0x13D4];
    int                unknown_1410;   // +0x1410 silo storage (House.cpp; BuildingType slot 29 weeder)
    char unknown_1414[0x142C - 0x1414];
    bool               unknown_142c;   // +0x142C BuildingType slots 33/43: no harvester discount
    bool               unknown_142d;   // +0x142D (TechnoClass slot 208: any weapon may target kind 36)
    char unknown_142e[0x1431 - 0x142E];
    bool               unknown_1431;   // +0x1431 (InfantryClass slot 87: scatter freely)
    char unknown_1432[0x1437 - 0x1432];
    bool               unknown_1437;   // +0x1437 AI triggers wait for the minimum (AITriggerType 0x0041C990; hypothesis)
    char unknown_1438[0x143C - 0x1438];
    float              unknown_143c;   // +0x143C an Engineer captures a building above this health ratio (InfantryClass slot 28)
    char unknown_1440[0x144C - 0x1440];
    int                unknown_144c;   // +0x144C frames between tiberium damage checks (FootClass::AI; hypothesis)
    char unknown_1450[0x1460 - 0x1450];
    double             unknown_1460;   // +0x1460 tiberium damage factor (FootClass::AI)
    char unknown_1468[0x147C - 0x1468];
    WarheadTypeClass * unknown_147c;   // +0x147C the tiberium damage warhead (FootClass::AI)
};

extern UnknownRules839848 *unknown_rules_839848;

// A game-mode value (0x00A3D298); Compute_CRC adds two flags for 0 and 5.
extern int unknown_game_mode_a3d298;
// Slot 76 passes the player's house (unknown_player_a35db4, shared/house.hpp)
// to slot 49.

// The type of ObjectClass::unknown_slot64's function-local static: a cell
// with a user-declared destructor (its first use registers an exit thunk,
// 0x005D44F0, which the geometry header's CellStruct statics do not; name
// hypothesis).
struct UnknownStaticCell {
    UnknownStaticCell(CellStruct const &cell) : Cell(cell) {}
    ~UnknownStaticCell() {}
    CellStruct Cell;
};

// The cell containing a coordinate (256 leptons per cell).
inline CellStruct Coord_Cell(CoordStruct const &coord)
{
    CellStruct cell;
    cell.X = (short)(coord.X / 256);
    cell.Y = (short)(coord.Y / 256);
    return cell;
}

// A cell as the placement tests read it (view of CellClass; shared/map.hpp).
class UnknownPlacementCellView {
public:
    // Whether the cell can be entered (0x00478760; hypothesis: Is_Clear_To_Move).
    bool Unknown_00478760(int speed, bool arg2, bool arg3, int arg4, int arg5, int arg6, bool arg7);
    // Whether a building of the type may be placed in the cell for the house
    // (0x004718B0; hypothesis).
    bool Unknown_004718B0(int speed, class TechnoTypeClass const *type, HouseClass *house);
    // The nearest free infantry spot in the cell around a coordinate, or the
    // invalid coordinate (0x00A41170) when the cell is full (0x004764B0;
    // hypothesis: Closest_Free_Spot; argument names hypotheses).
    CoordStruct Closest_Free_Spot(CoordStruct const &coord, bool any = false, bool alt = false) const;
};

// The map (0x008324E0).
class UnknownMap8324E0 {
public:
    bool Unknown_0055A7F0(CoordStruct const &coord);  // 0x0055A7F0 (FootClass slot 282)
    void Unknown_0054A550(CoordStruct const &coord, int arg2, int arg3, int arg4);   // 0x0054A550 (InfantryClass slot 93)
    void Unknown_00552570(CellStruct const &cell);    // 0x00552570 (repairs the bridge at a cell; InfantryClass slot 93)
    void Unknown_00555A60(CellStruct const &cell);    // 0x00555A60 (the other bridge kind)
    bool Unknown_00569320(CellStruct const &cell);    // 0x00569320 (InfantryClass slot 28: a bridge hut's bridge is intact; hypothesis)
    int Unknown_0054F8F0(CellStruct const &cell, int zone, bool alt);   // 0x0054F8F0 (the cell's zone for a movement zone; InfantryClass slot 28)
    void Unknown_00631910(ObjectClass *object, int arg2, int arg3); // 0x00631910
    void Unknown_00631AF0(ObjectClass *object, int arg2, int arg3); // 0x00631AF0
    void Unknown_00632620(int *arg1);                 // 0x00632620
    ObjectClass *Unknown_0049EC40();                  // 0x0049EC40
    void Unknown_0049EC60(ObjectClass *object);       // 0x0049EC60
    // A cell on map edge `edge` near two cells (0x0049A700; argument meaning
    // unknown; AircraftClass slot 134 passes 4, 1, 0).
    CellStruct Unknown_0049A700(int edge, CellStruct const &cell1, CellStruct const &cell2, int arg4, int arg5, int arg6);
    int Unknown_00548070(CellStruct const &cell);     // 0x00548070
    CellStruct Unknown_00568ED0(CellStruct const &cell, CellStruct const &from);   // 0x00568ED0 (FootClass 0x004C4C30)
    UnknownPlacementCellView &Cell_At(CellStruct const &cell); // 0x00548070 as the cell itself
    UnknownPlacementCellView &Cell_At(CoordStruct const &coord); // 0x00548000 as the cell itself
    int Zone(CellStruct const &cell, int zone_type, bool alt); // 0x0054F8F0 (the cell's movement zone; hypothesis)
    DynamicVectorClass<Point2D> *Unknown_006328D0(BuildingTypeClass *type);    // 0x006328D0 (the type's foundation offsets; BuildingClass slots 264-266)
    void Unknown_0054AB70(CellStruct const &cell, ObjectClass *object);   // 0x0054AB70 (FootClass slot 71, cases 1 and 3; hypothesis: occupation)
    void Unknown_0054AF70(CellStruct const &cell, ObjectClass *object);   // 0x0054AF70 (FootClass slot 71, case 0)
    // Reveals the map around coord for house (0x0054A110; hypothesis:
    // Westwood's Sight_From; the meaning of the last five arguments is
    // unknown).
    void Sight_From(CoordStruct const &coord, int sight, HouseClass *house, int arg4, int arg5, int arg6, bool arg7, int arg8);
    bool Unknown_0054AAB0(CellStruct const &cell);              // 0x0054AAB0 (a valid cell; AircraftClass slot 182)
    bool Unknown_0055A740(CellClass *cell, int arg2);           // 0x0055A740 (AircraftClass slot 101)
    bool Unknown_005683C0(CoordStruct const &coord);            // 0x005683C0 (Tunnel.cpp)
    bool Unknown_00568140(CoordStruct const &coord);            // 0x00568140 (AircraftClass slot 101)
    void Unknown_004E09A0(int value);   // 0x004E09A0
    void Unknown_00499A90(ObjectClass *object);       // 0x00499A90 (removes an object; AnimClass)
    int Unknown_0055A280(CoordStruct const &coord);   // 0x0055A280 (ground height; hypothesis)
    bool Unknown_0055A660(CellStruct const &cell, bool arg2); // 0x0055A660
    bool Unknown_0054F7C0(CellStruct const &from, CellStruct const &to, int zone, bool arg4, unsigned char bridge, bool arg6);  // 0x0054F7C0 (a path test; FootClass slot 171)
    void Unknown_00499A40(ObjectClass *object);       // 0x00499A40 (puts it back; AnimClass 0x00422540)
    void Unknown_0054FB20(CellStruct const &cell);    // 0x0054FB20 (after a tiberium cell is cleared; AnimClass)
    void Unknown_00566340(CellStruct const &cell);    // 0x00566340
    bool Unknown_0055A660(CellStruct const *cell, int arg2);  // 0x0055A660 (FootClass slot 27; second declaration, to reconcile)
    int Unknown_0054E370(CellStruct const &cell);     // 0x0054E370 (a cell's zone or region; FootClass slot 93)
    // 0x005502E0: a reachable cell near `cell` for a speed type and zone
    // (hypothesis: Westwood's Nearby_Location; FootClass 0x004CCA40).
    CellStruct Unknown_005502E0(CellStruct const &cell, int speed, int zone_index, int zone, bool bridge, int arg6, int arg7, int arg8, int arg9, int arg10, int arg11, CellStruct const &arg12, int arg13);

    char unknown_000[0x120];
    int unknown_120;                    // +0x120 (0x00832600) the map's first cell X (hypothesis: MapCellX)
    int unknown_124;                    // +0x124 the first cell Y
    int unknown_128;                    // +0x128 the width in cells
    int unknown_12c;                    // +0x12C the height in cells
};
extern UnknownMap8324E0 unknown_map_8324e0;

class UnknownCellClass;

class ObjectClass : public AbstractClass {
public:
    ObjectClass();                                                         // 0x005D22E0
    ObjectClass(NoInitClass const &noinit);                                // 0x005D2500
    virtual ~ObjectClass();                                                // 0x005D2530

    // The direction from this object toward target (0x005D2730; hypothesis).
    UnknownFacingDir Direction_To(AbstractClass const *target) const;
    // The distance from this object to target (0x005D4CE0; hypothesis).
    int Distance_To(AbstractClass const *target) const;

    virtual HRESULT __stdcall Load(IStream *stream);                       // 0x005D4760
    virtual void Detach(AbstractClass *target, bool all = true);           // 0x005D3BD0
    virtual void Compute_CRC(WWCRCEngine &crc) const;                      // 0x005D4B10
    virtual bool unknown_slot17() const;                                   // 0x005D4F10
    virtual CoordStruct Center_Coord() const;                              // 0x005D4E40
    virtual bool unknown_slot20() const;                                   // 0x005D53E0
    virtual bool unknown_slot21() const;                                   // 0x005D5410
    virtual void AI();                                                     // 0x005D27F0

    virtual bool unknown_slot24();                                         // slot 24 (+0x60) 0x423d10
    virtual int unknown_slot25(bool arg1, int arg2);                        // slot 25 (+0x64) 0x423d20
    virtual void *unknown_slot26();                                        // slot 26 (+0x68) 0x5d27b0
    virtual int unknown_slot27(CellStruct const *cell, bool arg2, int arg3);              // slot 27 (+0x6C) 0x5d2bb0
    virtual int unknown_slot28(ObjectClass *object, int arg2);                        // slot 28 (+0x70) 0x5d2ba0
    virtual int unknown_slot29() const;                                    // slot 29 (+0x74) 0x5d2bc0
    virtual bool unknown_slot30() const;                                   // slot 30 (+0x78) 0x5d5490
    virtual bool unknown_slot31();                                         // slot 31 (+0x7C) 0x423d30
    virtual TechnoTypeClass *unknown_slot32();                             // slot 32 (+0x80) 0x5d5440 (the techno type; 0 here)
    virtual ObjectTypeClass *Class_Of() const;                             // slot 33 (+0x84) 0x4cddd0
    virtual int unknown_slot34();                                          // slot 34 (+0x88) 0x5d2c00
    virtual wchar_t const *unknown_slot35();                                          // slot 35 (+0x8C) 0x423d40
    virtual bool unknown_slot36();                                         // slot 36 (+0x90) 0x5d2c10
    virtual bool unknown_slot37();                                         // slot 37 (+0x94) 0x5d2c20
    virtual bool unknown_slot38();                                         // slot 38 (+0x98) 0x5d2c30
    virtual bool unknown_slot39();                                         // slot 39 (+0x9C) 0x5d2c40
    virtual CoordStruct unknown_slot40();                                  // slot 40 (+0xA0) 0x41b240
    virtual CoordStruct unknown_slot41(int arg1) const;                    // slot 41 (+0xA4) 0x5d54f0
    virtual CoordStruct unknown_slot42() const;                            // slot 42 (+0xA8) 0x41b270
    virtual CoordStruct unknown_slot43(int arg1);                        // slot 43 (+0xAC) 0x423d50
    virtual CoordStruct unknown_slot44(int arg1);                          // slot 44 (+0xB0) 0x41b2a0 (the center; ret 8)
    virtual int unknown_slot45() const;                                    // slot 45 (+0xB4) 0x5d5450
    virtual bool unknown_slot46(int arg1);                                  // slot 46 (+0xB8) 0x5d52f0
    virtual bool unknown_slot47();                                         // slot 47 (+0xBC) 0x423d90
    virtual bool unknown_slot48();                                         // slot 48 (+0xC0) 0x423da0
    virtual bool unknown_slot49(HouseClass *house);                                 // slot 49 (+0xC4) 0x423db0
    virtual ObjectTypeClass *unknown_slot50(bool arg1);                                  // slot 50 (+0xC8) 0x41b2d0
    virtual HouseClass *unknown_slot51(bool arg1);                                  // slot 51 (+0xCC) 0x41b2e0
    virtual bool unknown_slot52();                                          // slot 52 (+0xD0) 0x5d3700
    virtual bool unknown_slot53(CoordStruct const *coord, int dir);                        // slot 53 (+0xD4) 0x5d3890
    virtual void unknown_slot54(bool arg1);                                  // slot 54 (+0xD8) 0x5d3c10
    virtual void unknown_slot55(int arg1);                                 // slot 55 (+0xDC) 0x5d2c50
    virtual bool unknown_slot56(int arg1);                                  // slot 56 (+0xE0) 0x5d4240
    virtual int unknown_slot57();                                          // slot 57 (+0xE4) 0x5d2ac0
    virtual void unknown_slot58(CoordStruct const &coord);                                  // slot 58 (+0xE8) 0x5d4960
    virtual void unknown_slot59(CoordStruct const &coord);                                  // slot 59 (+0xEC) 0x5d49e0
    virtual void unknown_slot60();                                         // slot 60 (+0xF0) 0x5d4e90
    virtual void unknown_slot61();                                         // slot 61 (+0xF4) 0x5d2c60
    virtual int unknown_slot62(TechnoClass *techno);                                  // slot 62 (+0xF8) 0x5d2c70
    virtual bool unknown_slot63(Rect *bounds, bool arg2, bool arg3);       // slot 63 (+0xFC) 0x5d34e0 (draws into bounds; hypothesis)
    virtual CellStruct const *unknown_slot64(int arg1);                                // slot 64 (+0x100) 0x5d4470
    virtual void unknown_slot65(int arg1, int arg2);                       // slot 65 (+0x104) 0x423dc0
    virtual void unknown_slot66(int arg1, int arg2);                       // slot 66 (+0x108) 0x423dd0
    virtual void unknown_slot67(int arg1, int arg2) {}                     // slot 67 (+0x10C) kept copy 0x595120 (Mission.cpp)
    virtual void unknown_slot68(int arg1, int arg2);                       // slot 68 (+0x110) 0x5d4e70
    virtual void unknown_slot69();                                         // slot 69 (+0x114) 0x5d2c80
    virtual void unknown_slot70(int arg1, int arg2);                       // slot 70 (+0x118) 0x5d2c90
    virtual bool unknown_slot71(int arg1);                                 // slot 71 (+0x11C) 0x5d4160 (callers test al: TechnoClass 0x006C2550, BulletClass 0x0045F6F0)
    virtual int unknown_slot72(int arg1);                                  // slot 72 (+0x120) 0x5d3060
    virtual Rect unknown_slot73();                                         // slot 73 (+0x124) 0x5d31c0 (the drawn area; ret 4)
    virtual void unknown_slot74(int arg1);                                 // slot 74 (+0x128) 0x41b2f0
    virtual void unknown_slot75();                                         // slot 75 (+0x12C) 0x5d36e0
    virtual bool unknown_slot76();                                         // slot 76 (+0x130) 0x5d54b0
    virtual bool unknown_slot77(int arg1, int arg2, int arg3, int arg4);   // slot 77 (+0x134) 0x5d2cb0
    virtual bool unknown_slot78(int arg1, int arg2, int arg3);             // slot 78 (+0x138) 0x5d2ca0
    virtual void unknown_slot79(int arg1);                                 // slot 79 (+0x13C) 0x5d2cc0
    virtual bool unknown_slot80();                                         // slot 80 (+0x140) 0x5d2e70
    virtual void unknown_slot81();                                         // slot 81 (+0x144) 0x5d2df0
    virtual void unknown_slot82(int arg1);                                 // slot 82 (+0x148) 0x423de0
    virtual bool unknown_slot83();                                         // slot 83 (+0x14C) 0x41b300
    virtual bool unknown_slot84(CoordStruct const &coord, int weapon);     // slot 84 (+0x150) 0x5d2cd0
    virtual int unknown_slot85(int arg1);                                  // slot 85 (+0x154) 0x5d2ce0
    virtual int unknown_slot86(int *damage, int distance, WarheadTypeClass *warhead, TechnoClass *source, bool forced, int arg6); // slot 86 (+0x158) 0x5d3d20
    virtual void unknown_slot87(CoordStruct const &source, bool forced, bool nokidding);             // slot 87 (+0x15C) 0x5d2cf0
    virtual bool unknown_slot88();                                         // slot 88 (+0x160) 0x5d2d00
    virtual void unknown_slot89();                                         // slot 89 (+0x164) 0x5d2d10
    virtual int unknown_slot90();                                          // slot 90 (+0x168) 0x5d2d20
    virtual int unknown_slot91();                                          // slot 91 (+0x16C) 0x5d2d30
    virtual void unknown_slot92(int arg1);                                 // slot 92 (+0x170) 0x41b310
    virtual void unknown_slot93(int arg1);                                 // slot 93 (+0x174) 0x423df0
    virtual BuildingClass *Who_Can_Build_Me(bool in_theory, bool legal);   // slot 94 (+0x178) 0x5d4500 (RA1 name)
    virtual int unknown_slot95(int arg1, int arg2, int arg3);              // slot 95 (+0x17C) 0x5d3cb0
    virtual bool unknown_slot96(HouseClass *house);                       // slot 96 (+0x180) 0x5d4230
    virtual void unknown_slot97(int arg1);                                 // slot 97 (+0x184) 0x5d2d40
    virtual void unknown_slot98(int arg1);                                 // slot 98 (+0x188) 0x5d2d50
    virtual void unknown_slot99(int path, char waypoint);                       // slot 99 (+0x18C) 0x5d53d0
    virtual int unknown_slot100(int arg1);                                 // slot 100 (+0x190) 0x5d2d60
    virtual int unknown_slot101(int arg1, int arg2, int arg3, int arg4, int arg5); // slot 101 (+0x194) 0x423e00
    virtual int unknown_slot102(UnknownCellClass *from, int facing, int *level, bool *ramp, UnknownCellClass *to); // slot 102 (+0x198) 0x423e10
    virtual void unknown_slot103(CoordStruct const &coord);                // slot 103 (+0x19C) 0x5d51c0
    virtual CellStruct unknown_slot104() const;                                 // slot 104 (+0x1A0) 0x41b320
    virtual AbstractClass *unknown_slot105();                                        // slot 105 (+0x1A4) 0x5d51e0
    virtual CellStruct unknown_slot106() const;                                 // slot 106 (+0x1A8) 0x5d5240
    virtual int unknown_slot107() const;                                   // slot 107 (+0x1AC) 0x5d5290
    virtual int unknown_slot108() const;                                   // slot 108 (+0x1B0) 0x5d4810
    virtual void unknown_slot109(int arg1);                                // slot 109 (+0x1B4) 0x5d4860
    virtual int unknown_slot110() const;                                   // slot 110 (+0x1B8) 0x5d4800
    virtual bool unknown_slot111();                                        // slot 111 (+0x1BC) 0x423e20
    virtual bool unknown_slot112();                                        // slot 112 (+0x1C0) 0x423e30
    virtual bool unknown_slot113();                                        // slot 113 (+0x1C4) 0x423e40
    virtual bool unknown_slot114();                                        // slot 114 (+0x1C8) 0x423e50
    virtual int unknown_slot115();                                         // slot 115 (+0x1CC) 0x423e60

    void unknown_func_5d2710();                                            // 0x005D2710
    bool Attach_Tag(TagClass *tag);                                        // 0x005D4430 (name hypothesis)
    bool operator<(ObjectClass const &other) const;                        // 0x005D4AB0 (by slot 45)
    bool operator>(ObjectClass const &other) const;                        // 0x005D4AE0 (by slot 45)
    int unknown_func_5d27d0(char const *name) const;                        // 0x005D27D0 (type ID compare)
    int Unknown_005D47D0() const;                                          // 0x005D47D0 (a height level)
    int Distance_Squared(ObjectClass const *other) const;                  // 0x005D4DA0 (x/y; name hypothesis)
    int Distance_Squared(CoordStruct const &coord) const;                  // 0x005D4E00
    void unknown_func_5d4920(int z);                                       // 0x005D4920
    int unknown_5d47d0();                                                  // 0x005D47D0 (the cell level, +4 on a bridge)
    int unknown_5d4c00(AbstractClass *target);                             // 0x005D4C00 (a distance to target; UnitClass slot 304)
    double Health_Ratio() const;                                           // 0x005D4540
    void Set_Health_Ratio(double ratio);                                   // 0x005D4560
    int unknown_func_5d45b0() const;                                       // 0x005D45B0
    int unknown_func_5d4600() const;                                       // 0x005D4600
    int unknown_func_5d4670() const;                                       // 0x005D4670
    int unknown_func_5d46b0() const;                                       // 0x005D46B0 (0, 1 or 2)
    void unknown_func_5d5520(int value);                                   // 0x005D5520

    UnknownTriple unknown_24;               // +0x24
    ObjectClass *unknown_30;                // +0x30
    TagClass *unknown_34;                   // +0x34 (tag hypothesis: Attach_Tag counts on +0x2C)
    BombClass *unknown_38;                  // +0x38
    UnknownAudioController unknown_3c;      // +0x3C
    UnknownAudioController unknown_50;      // +0x50
    int unknown_64;                         // +0x64
    bool unknown_68;                        // +0x68
    int Strength;                           // +0x6C health (0xFF when constructed; hypothesis)
    int unknown_70;                         // +0x70
    bool unknown_74;                        // +0x74
    bool unknown_75;                        // +0x75
    bool unknown_76;                        // +0x76
    bool unknown_77;                        // +0x77
    bool unknown_78;                        // +0x78
    bool unknown_79;                        // +0x79
    bool unknown_7a;                        // +0x7A
    bool unknown_7b;                        // +0x7B
    bool unknown_7c;                        // +0x7C
    bool unknown_7d;                        // +0x7D
    int unknown_80;                         // +0x80
    bool unknown_84;                        // +0x84
    bool unknown_85;                        // +0x85
    CoordStruct Coord;                      // +0x88
    UnknownObject5394F0 *unknown_94;        // +0x94
};

// Global object lists (names unknown).
extern DynamicVectorClass<ObjectClass *> unknown_objects_a40368;   // 0x00A40368
extern DynamicVectorClass<ObjectClass *> unknown_objects_ac0d60;   // 0x00AC0D60
extern DynamicVectorClass<AbstractClass *> unknown_objects_ac0cb0; // 0x00AC0CB0 (objects and types; defined as AbstractClass * at 0x006EC3A0's unit)
extern DynamicVectorClass<AbstractClass *> unknown_abstracts_ac0bf8;   // 0x00AC0BF8 (TechnoClass +0x108 holders, bullets)
extern DynamicVectorClass<AbstractClass *> unknown_abstracts_ac0d08;   // 0x00AC0D08 (technos, supers)
extern DynamicVectorClass<ObjectClass *> unknown_objects_ac0c58;   // 0x00AC0C58
extern DynamicVectorClass<ObjectClass *> unknown_objects_ac0cd8;   // 0x00AC0CD8
extern DynamicVectorClass<ObjectClass *> unknown_objects_a40c60;   // 0x00A40C60 (objects with unknown_77 set)


#endif
