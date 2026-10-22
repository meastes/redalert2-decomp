// TeamClass: a live AI team (Team.cpp, 0x006B7240-0x006BE75D; RTTI vtables
// 0x007AC950 primary, 0x007AC934 IRTTITypeInfo at +4, 0x007AC92C
// INoticeSink, 0x007AC924 INoticeSource).
//
// Layout (from the constructor 0x006B7430, Load 0x006BAAE0 and Compute_CRC
// 0x006BAC30; names are hypotheses, the rest stays unknown_):
//   +0x24  TeamTypeClass *Class
//   +0x28  ScriptClass *Script        new ScriptClass(Class->Script)
//   +0x2C  HouseClass *Owner
//   +0x30..+0x4C  eight words (+0x44 the third constructor argument)
//   +0x50  int unknown_50            frame when created
//   +0x54  FootClass *Member         first member (chained at +0x4C8)
//   +0x58  CDTimerClass<FrameTimerClass>
//   +0x64  a timer of the same shape whose NoInitClass constructor is out of line
//   +0x70  TagClass *Tag             new TagClass(Class->Tag)
//   +0x74  16 bool flags (names from YRpp's TeamClass, hypotheses; the
//          constructor sets +0x7A, +0x7D and +0x80; script handlers set
//          StepCompleted +0x80)
//   +0x84  int unknown_84[6]         cleared by the constructor (CRC'd as 0x18 bytes)
//   size 0x9C (Size_Of)
#ifndef RA2_SHARED_TEAM_HPP
#define RA2_SHARED_TEAM_HPP

#include "shared/abstract_type.hpp"
#include "shared/cd_timer.hpp"
#include "shared/techno.hpp"   // UnknownTimer423F60

class TeamTypeClass;
class ScriptClass;
class TagClass;
class FootClass;
class ScriptMissionClass;

extern "C" GUID const CLSID_TeamClass;            // 0x007A1CD0

class TeamClass : public AbstractClass {
public:
    TeamClass(NoInitClass const &noinit) :                          // (inlined into Load)
        AbstractClass(noinit), unknown_58(noinit), unknown_64(noinit) {}
    virtual ~TeamClass();                                           // 0x006B7770 (scalar deleting 0x006BE740)

    void unknown_func_6bd990(int value);                            // 0x006BD990 (stores value in every member)

    // Script action handlers (second argument unknown).
    void TMission_unknown_6bc1e0(ScriptMissionClass const &mission, int unknown);  // 0x006BC1E0 (jump to line Data - 2)
    void TMission_unknown_6bc250(ScriptMissionClass const &mission, int unknown);  // 0x006BC250 (nothing)
    void TMission_unknown_6bd7f0(ScriptMissionClass const &mission, int unknown);  // 0x006BD7F0 (also sets IsSuspended)

    virtual HRESULT __stdcall GetClassID(GUID *clsid);              // 0x006BABF0 slot 3
    virtual HRESULT __stdcall Load(IStream *stream);                // 0x006BAAE0 slot 5
    virtual HRESULT __stdcall Save(IStream *stream, BOOL clear_dirty);  // 0x006BABD0 slot 6

    virtual void Detach(AbstractClass *target, bool all = true);    // 0x006B9590 slot 10
    virtual int Kind_Of() const { return 0x22; }                    // 0x006BE730 slot 11 (inline)
    virtual int Size_Of() const { return sizeof(TeamClass); }       // 0x006BE720 slot 12 (inline)
    virtual void Compute_CRC(WWCRCEngine &crc) const;               // 0x006BAC30 slot 13
    virtual void AI();                                              // 0x006B7AD0 slot 23

    TeamTypeClass *Class;           // +0x24
    ScriptClass *Script;            // +0x28
    HouseClass *Owner;              // +0x2C
    AbstractClass *unknown_30;      // +0x30 (swizzled; class unknown)
    AbstractClass *unknown_34;      // +0x34 (swizzled; class unknown)
    AbstractClass *unknown_38;      // +0x38 (swizzled; class unknown)
    AbstractClass *unknown_3c;      // +0x3C (swizzled; class unknown)
    AbstractClass *unknown_40;      // +0x40 (swizzled; class unknown)
    AbstractClass *unknown_44;      // +0x44 (swizzled; class unknown)
    int unknown_48;                 // +0x48
    int unknown_4c;                 // +0x4C
    int unknown_50;                 // +0x50
    FootClass *Member;              // +0x54
    CDTimerClass<FrameTimerClass> unknown_58;   // +0x58
    UnknownTimer423F60 unknown_64;              // +0x64 (NoInitClass constructor out of line)
    TagClass *Tag;                  // +0x70
    bool IsTransient;                  // +0x74
    bool NeedsReGrouping;              // +0x75
    bool GuardSlowerIsNotUnderStrength;// +0x76
    bool IsForcedActive;               // +0x77
    bool IsHasBeen;                    // +0x78
    bool IsFullStrength;               // +0x79
    bool IsUnderStrength;              // +0x7A
    bool IsReforming;                  // +0x7B
    bool IsLagging;                    // +0x7C
    bool NeedsToDisappear;             // +0x7D
    bool JustDisappeared;              // +0x7E
    bool IsMoving;                     // +0x7F
    bool StepCompleted;                // +0x80
    bool TargetNotAssigned;            // +0x81
    bool IsLeavingMap;                 // +0x82
    bool IsSuspended;                  // +0x83
    int unknown_84[6];              // +0x84
};

extern DynamicVectorClass<TeamClass *> Teams;      // 0x00866178

#endif
