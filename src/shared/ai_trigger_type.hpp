// AITriggerTypeClass: an AI trigger type (AITrigger.cpp, 0x0041C5C0-
// 0x0041E316; RTTI vtables 0x0079B780 primary, 0x0079B764 at +4,
// 0x0079B75C, 0x0079B754). Layout from the constructor 0x0041C5C0, Load
// 0x0041C7B0 (pointer fixups at +0xD8, +0xDC, +0xE0) and Compute_CRC
// 0x0041C850; Size_Of 0x110, Kind_Of 0x3B. Every type is listed in
// unknown_AITriggerTypeClass_list_00a3d260 (defined in the unit at 0x004D2BA0).
// Member names are placeholders.
#ifndef RA2_SHARED_AI_TRIGGER_TYPE_HPP
#define RA2_SHARED_AI_TRIGGER_TYPE_HPP

#include "shared/abstract_type.hpp"
#include "shared/ccini_class.hpp"
#include "shared/crt_memory.hpp"
#define VECTOR_IMPLEMENT_VECTOR_ACCESSORS
#include "shared/vector_class.hpp"

#ifndef E_POINTER
#define E_POINTER ((HRESULT)0x80004003L)
#endif

extern "C" GUID const CLSID_AITriggerTypeClass;     // 0x007A1EA0
extern char const *unknown_none_name_7ceacc;        // 0x007CEACC -> "<none>"
extern char const *unknown_all_name_7cead0;         // 0x007CEAD0 -> "<all>"
extern char const *unknown_section_79b748;          // 0x0079B748 -> "AITriggerTypes"
extern DynamicVectorClass<class HouseTypeClass *> HouseTypes;     // 0x00A35D08
extern "C" int __cdecl sprintf(char *buffer, char const *format, ...);
extern "C" char *__cdecl strtok(char *string, char const *delimiters);
extern "C" int __cdecl atoi(char const *string);
extern "C" double __cdecl atof(char const *string);
extern "C" long __cdecl strtol(char const *string, char **end, int base);
extern "C" int __cdecl isspace(int c);
char *__fastcall strtrim(char *buffer);                     // 0x006EEF10

// Only what Read_INI uses of the team and task force types (full proposals
// in build/class-work/Merge4/shared/team_type.hpp and task_force.hpp).
class TaskForceClass : public AbstractTypeClass {
public:
    int Max_Tech_Level() const;                             // 0x006B7140 (name hypothesis)
};
class TeamTypeClass : public AbstractTypeClass {
public:
    static TeamTypeClass *__fastcall Find_By_ID_Or_Name(char const *name);  // 0x006BF260
    unsigned char unknown_98[0x44];                         // +0x98 not recovered here
    TaskForceClass *TaskForce;                              // +0xDC
};

// The techno type lookups (the shared type headers do not yet declare
// Find_Index; ccini_extra.hpp names 0x0050A070/0x0070A890 after the anim
// types, but they index InfantryTypes/UnitTypes).
class InfantryTypeClass { public: static int __fastcall Find_Index(char const *name); };  // 0x0050A070
class UnitTypeClass { public: static int __fastcall Find_Index(char const *name); };      // 0x0070A890
class AircraftTypeClass { public: static int __fastcall Find_Index(char const *name); };  // 0x0041BE60
class BuildingTypeClass { public: static int __fastcall Find_Index(char const *name); };  // 0x004583D0
class HouseTypeClass { public: static int __fastcall Find_Index(char const *name); };     // 0x004F94D0
extern DynamicVectorClass<InfantryTypeClass *> InfantryTypes;   // 0x00A40350
extern DynamicVectorClass<UnitTypeClass *> UnitTypes;           // 0x00A35D48
extern DynamicVectorClass<AircraftTypeClass *> AircraftTypes;   // 0x00A3D278
extern DynamicVectorClass<BuildingTypeClass *> BuildingTypes;   // 0x00A35CD8

class AITriggerTypeClass : public AbstractTypeClass {
public:
    AITriggerTypeClass(char const *ini_name);                   // 0x0041C5C0
    AITriggerTypeClass(NoInitClass const &noinit) : AbstractTypeClass(noinit) {}
    virtual ~AITriggerTypeClass();                              // 0x0041C6F0

    virtual HRESULT __stdcall GetClassID(GUID *classid);        // 0x0041C770
    virtual HRESULT __stdcall Load(IStream *stream);            // 0x0041C7B0
    virtual HRESULT __stdcall Save(IStream *stream, BOOL clear_dirty);  // 0x0041C830
    virtual int Kind_Of() const;                                // 0x0041E270
    virtual int Size_Of() const;                                // 0x0041E280
    virtual void Compute_CRC(WWCRCEngine &crc) const;           // 0x0041C850
    virtual bool Read_INI(CCINIClass &ini);                     // 0x0041D7E0
    virtual bool Write_INI(CCINIClass &ini) const;              // 0x0041DD60

    int ConditionType;              // +0x098 (-1; selects the comparator in Compute_CRC)
    int unknown_9c;                 // +0x09C
    int unknown_a0;                 // +0x0A0
    bool unknown_a4;                // +0x0A4
    int unknown_a8;                 // +0x0A8 (-1)
    int unknown_ac;                 // +0x0AC
    int unknown_b0;                 // +0x0B0
    int unknown_b4;                 // +0x0B4 (not set by the constructor)
    double Weight;                  // +0x0B8 (1.0; hypothesis)
    double MinWeight;               // +0x0C0 (1.0)
    double MaxWeight;               // +0x0C8 (1.0)
    bool unknown_d0;                // +0x0D0
    bool unknown_d1;                // +0x0D1
    bool unknown_d2;                // +0x0D2 (true)
    bool unknown_d3;                // +0x0D3 (true)
    bool unknown_d4;                // +0x0D4 (true)
    AbstractTypeClass *unknown_d8;  // +0x0D8
    TeamTypeClass *unknown_dc;      // +0x0DC
    TeamTypeClass *unknown_e0;      // +0x0E0
    unsigned char Comparator[0x20]; // +0x0E4 (written as hex; the first two dwords are CRC'd)
    int unknown_104;                // +0x104
    int unknown_108;                // +0x108
    int unknown_10c;                // +0x10C (size 0x110; not set by the constructor)
};

extern DynamicVectorClass<AITriggerTypeClass *> unknown_AITriggerTypeClass_list_00a3d260;   // 0x00A3D260

#endif
