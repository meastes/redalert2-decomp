// Game types the CCINIClass readers and writers use, declared only as far
// as CCINI.cpp needs them (fields and members not listed are not
// recovered). Proposed alongside shared/ccini_class.hpp; it pulls in
// shared/object_type.hpp, so a unit including it also gets the
// unknown_geometry header statics.
//
// Find_Index (static, __fastcall) returns the index in the type's global
// list of the type whose ID equals the name ignoring case, or -1.
#ifndef SHARED_CCINI_EXTRA_HPP
#define SHARED_CCINI_EXTRA_HPP

#include "shared/object_type.hpp"

class TechnoTypeClass : public ObjectTypeClass {
};

class AnimTypeClass : public ObjectTypeClass {
public:
    static int __fastcall Find_Index(char const *name);     // 0x0050A070 (-1 also for "<none>", "none")
};

class VoxelAnimTypeClass : public ObjectTypeClass {
public:
    static int __fastcall Find_Index(char const *name);     // 0x0070A890
};

class AircraftTypeClass : public TechnoTypeClass {
public:
    static int __fastcall Find_Index(char const *name);     // 0x0041BE60
};

class BuildingTypeClass : public TechnoTypeClass {
public:
    static int __fastcall Find_Index(char const *name);     // 0x004583D0
};

// House (country) types: 0x004F94D0 also matches a second name and answers
// -2 for one special name.
class HouseTypeClass : public AbstractTypeClass {
public:
    HouseTypeClass(char const *name);                      // 0x004F90F0 (0x1B0 bytes)

    // Overrides declared so the type is concrete (not recovered here).
    virtual HRESULT __stdcall GetClassID(GUID *classid);
    virtual HRESULT __stdcall Load(IStream *stream);
    virtual HRESULT __stdcall Save(IStream *stream, BOOL clear_dirty);
    virtual int Kind_Of() const;
    virtual int Size_Of() const;
    static int __fastcall Find_Index(char const *name);     // 0x004F94D0

    unsigned char unknown_0x98[0x20];   // +0x98 not recovered
    int House;                          // +0xB8 the HousesType this type defines (owner bit index)
    unsigned char unknown_0xBC[0xF4];   // +0xBC not recovered (size 0x1B0)
};

// A side: the house types (indices) that belong to it (vtable 0x007AB270,
// constructor 0x0067AE10 builds the list at +0x98).
class SideClass : public AbstractTypeClass {
public:
    SideClass(char const *name);                           // 0x0067AE10 (0xB4 bytes)

    // Overrides declared so the type is concrete (not recovered here).
    virtual HRESULT __stdcall GetClassID(GUID *classid);
    virtual HRESULT __stdcall Load(IStream *stream);
    virtual HRESULT __stdcall Save(IStream *stream, BOOL clear_dirty);
    virtual int Kind_Of() const;
    virtual int Size_Of() const;
    static int __fastcall Find_Index(char const *name);     // 0x0067AF90

    TypeList<int> Houses;   // +0x98
};

extern DynamicVectorClass<TechnoTypeClass *> TechnoTypes;           // 0x00A40AB8 (every techno type)
extern DynamicVectorClass<AnimTypeClass *> AnimTypes;               // 0x00A40350
extern DynamicVectorClass<VoxelAnimTypeClass *> VoxelAnimTypes;     // 0x00A35D48
extern DynamicVectorClass<AircraftTypeClass *> AircraftTypes;       // 0x00A3D278
extern DynamicVectorClass<BuildingTypeClass *> BuildingTypes;       // 0x00A35CD8
extern DynamicVectorClass<SideClass *> Sides;                       // 0x008661B0

// Movement types, named Foot, Track, Wheel, Hover, Winged, Float,
// Amphibious, FloatBeach (table 0x007D38A8); names of the values are not
// recovered.
enum SpeedType {
    SPEED_NONE = -1
};
char const *__fastcall Name_From_Speed(SpeedType speed);   // 0x00482F60 ("<none>" when out of range)
SpeedType __fastcall Speed_From_Name(char const *name);    // 0x00482F20 (-1 when unknown)

// Layers, named Underground, Surface, Ground, Air, Top (table 0x007D38C8).
enum LayerType {
    LAYER_NONE = -1
};
char const *__fastcall Name_From_Layer(LayerType layer);   // 0x00482FC0
LayerType __fastcall Layer_From_Name(char const *name);    // 0x00482F80

// A three-level setting named None, Normal, Strong (name table 0x007D1A98,
// read by CCINIClass::Get_Level 0x0046C9D0); what it grades is not known.
enum LevelType {
    LEVEL_NONE,
    LEVEL_NORMAL,
    LEVEL_STRONG
};
extern char const *LevelNames[];                            // 0x007D1A98

// The 18 veteran abilities, named FASTER, STRONGER, FIREPOWER, SCATTER,
// ROF, SIGHT, CLOAK, TIBERIUM_PROOF, VEIN_PROOF, SELF_HEAL, EXPLODES,
// RADAR_INVISIBLE, SENSORS, FEARLESS, C4, TIBERIUM_HEAL, GUARD_AREA,
// CRUSHER (table 0x007F9978); one flag each.
int __fastcall Ability_From_Name(char const *name);        // 0x00713300 (-1 when unknown)

struct AbilitiesStruct {
    bool Ability[18];
};

// A reference to a game object: its ID and its kind (Kind_Of, slot 11);
// kind 0 means none. Five bytes, byte-packed: copies move a dword and a
// byte. Names are hypotheses.
#pragma pack(push, 1)
class TargetClass {
public:
    TargetClass() : Kind(0) {}
    TargetClass(AbstractClass *object);                     // 0x006B54A0
    // Unpacks As_Target's form.
    TargetClass(int target)
    {
        Kind = target >> 24;
        ID = target & 0x00FFFFFF;
    }

    // The referenced type object, or null.
    AbstractTypeClass *As_Type() const;                     // 0x006B5D20

    bool Is_Valid() const { return Kind != 0; }
    // The packed form: kind in the top byte, the low 24 bits of the ID.
    int As_Target() const { return (Kind << 24) | (ID & 0x00FFFFFF); }

    int ID;                 // +0x00
    unsigned char Kind;     // +0x04
};
#pragma pack(pop)

// ----- unit 3 (CCINI.cpp 0x004696B0-0x0046B0B0) -----

// Armor kinds none, flak, plate, light, medium, heavy, wood, steel,
// concrete, special_1, special_2 (names 0x0079DE28).
enum ArmorType {
    ARMOR_NONE
};
extern char const *ArmorNames[];                            // 0x0079DE28
ArmorType __fastcall Armor_From_Name(char const *name);    // 0x00733A20

// Crate powerups Money, Unit, HealBase, Cloak, ... Pod (names 0x0079DE54).
enum CrateType {
    CRATE_MONEY
};
extern char const *CrateNames[];                            // 0x0079DE54
CrateType __fastcall Crate_From_Name(char const *name);    // 0x00482DA0

// Edges North, East, South, West, Air (names 0x0079AB50).
enum SourceType {
    SOURCE_NORTH
};
SourceType __fastcall Source_From_Name(char const *name);  // 0x00482AB0

// Theaters (TEMPERATE, ...): Theater_From_Name 0x00482B10.
enum TheaterType {
    THEATER_TEMPERATE
};
TheaterType __fastcall Theater_From_Name(char const *name); // 0x00482B10

// Land types Clear, Road, Water, Rock, ... (names 0x007D3878).
enum LandType {
    LAND_CLEAR
};
char const *__fastcall Name_From_Land(LandType land);      // 0x00482F00
LandType __fastcall Land_From_Name(char const *name);      // 0x00482EB0

// Unit categories Soldier, Civilian, VIP, Recon, AFV, IFV, LRFS, Support,
// Transport, AirPower, AirLift ({description, name} pairs at 0x007D17E0).
enum CategoryType {
    CATEGORY_SOLDIER
};
char const *__fastcall Name_From_Category(CategoryType category);   // 0x00468EC0
CategoryType __fastcall Category_From_Name(char const *name);       // 0x00468EE0

// {name, value} tables searched by name.
struct NameValueStruct {
    char const *Name;
    int Value;
};
extern NameValueStruct PipNames[5];             // 0x007D1970 green, yellow, white, red, blue
extern NameValueStruct PipScaleNames[4];        // 0x007D1998 Ammo, Tiberium, Passengers, Power
extern NameValueStruct FoundationNames[22];     // 0x007D19B8 1x1, 2x1, ... 0x0
extern char const *MovementZoneNames[12];       // 0x007D1A68 Normal, Crusher, ... WaterBeach
extern char const *ActionNames[66];             // 0x0079D888 None, Move, NoMove, ...

// Hue/saturation/value colour: three bytes like RGBClass (CCINIClass::Get_HSV
// 0x0046A130). Names are hypotheses.
class HSVClass {
public:
    HSVClass(unsigned char hue, unsigned char saturation, unsigned char value)
        : Hue(hue), Saturation(saturation), Value(value) {}

    unsigned char Hue;          // +0x00
    unsigned char Saturation;   // +0x01
    unsigned char Value;        // +0x02
};

// AbstractClass kinds <none>, Unit, Aircraft, AircraftType, Anim, ...
// ({name, value} pairs at 0x007CD978).
enum RTTIType {
    RTTI_NONE
};
char const *__fastcall Name_From_RTTI(RTTIType rtti);      // 0x0040DB60
RTTIType __fastcall RTTI_From_Name(char const *name);      // 0x0040DB90

// Building AI categories DontCare, Tech, Power, Resource, Infrastructure,
// Combat ({name, value} pairs at 0x007CFC40).
enum BuildCat {
    BUILDCAT_DONTCARE
};
char const *__fastcall Name_From_BuildCat(BuildCat category);   // 0x00457A50
BuildCat __fastcall BuildCat_From_Name(char const *name);       // 0x00457A80

class HouseTypeClass;
extern DynamicVectorClass<HouseTypeClass *> HouseTypes;     // 0x00A35D08

// Owner bits: 1 << the house type's index, or 0 for an unknown name.
int __fastcall Owner_From_Name(char const *name);          // 0x00482DE0

// HouseClass and Houses: shared/house.hpp.

// Super weapon types (fields beyond AbstractTypeClass not recovered).
class SuperWeaponTypeClass : public AbstractTypeClass {
public:
    static int __fastcall Find_Index(char const *name);     // 0x0069F790
};
extern DynamicVectorClass<SuperWeaponTypeClass *> SuperWeaponTypes; // 0x00A40338

// EVA voices: Find_Index 0x00716640 (-1 for a null name).
class VoxClass {
public:
    static int __fastcall Find_Index(char const *name);
};

// The music player (object 0x00A35D78): theme by file name and back.
class ThemeClass {
public:
    int From_Name(char const *name) const;                  // 0x006E8510
    char const *Base_Name(int theme) const;                 // 0x006E7C40
};
extern ThemeClass Theme;                                    // 0x00A35D78

// A list of names at 0x00A71050 (what it names is not known); Find_Index
// 0x00482E60 returns the index of a name, -1 for "<none>" or unknown.
extern DynamicVectorClass<char const *> unknown_names_a71050;
int __fastcall unknown_name_index_482e60(char const *name);

// Sound effects: the name of a VocType (0x00714A00; "<none>" when out of range).
char const *__fastcall Voc_Name(int voc);

// Colour schemes (0x00AB6EF8): name pointer at +0x304; schemes whose field
// +0x310 is 1 are not chosen by name. Names are hypotheses.
class ColorScheme {
public:
    unsigned char unknown_0x000[0x304];
    char const *Name;                   // +0x304
    unsigned char unknown_0x308[0x08];
    int unknown_0x310;                  // +0x310
};
extern DynamicVectorClass<ColorScheme *> ColorSchemes;      // 0x00AB6EF8

// Edge names North, East, South, West, Air (0x0079AB50).
extern char const *SourceNames[];                           // 0x0079AB50

// Theater descriptions, 0x68 bytes each, starting with the name
// (TEMPERATE, ... at 0x0079AB68); the rest is not recovered.
struct TheaterDataStruct {
    char Name[0x68];
};
extern TheaterDataStruct Theaters[];                        // 0x0079AB68

#endif
