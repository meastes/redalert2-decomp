// Waypoint planning mode (Planning.cpp, unit 0x006101B0-0x0061C25F): the
// planned orders of selected units, drawn as nodes and lines on the map and
// released together. Class names follow the RTTI names of their vector
// instances (DynamicVectorClass<PlanningNodeClass *> 0x007A821C, ...<
// PlanningTokenClass *> 0x007A825C, ...<PlanningBranchClass *> 0x007A829C,
// ...<PlanningMemberClass *> 0x007A82BC); the classes themselves have no
// RTTI. Layouts come from the constructors; field names are hypotheses
// unless stated.
//
// TechnoClass +0x408 (shared/techno.hpp's UnknownTechno408, reached through
// TechnoClass::unknown_6d1430/unknown_6d1420) is the techno's
// PlanningTokenClass; renaming it there needs the TechnoClass population
// (892) re-planned, so the planning code casts.
#ifndef RA2_SHARED_PLANNING_HPP
#define RA2_SHARED_PLANNING_HPP

#include "shared/event.hpp"
#include "shared/techno.hpp"
#include "shared/house.hpp"

// Two lists Planning.cpp defines (0x00A76648 the planned events, 0x00A76700 the
// technos with a planning token). They are static members here rather than of
// EventClass/TechnoClass: in VC6 a static data member of class type takes a
// static-initializer counter value in every unit that sees its class, so
// declaring them in event.hpp/techno.hpp would renumber every unit including
// those headers.
struct PlanningLists {
    static DynamicVectorClass<EventClass *> unknown_list_00a76648;     // 0x00A76648
    static DynamicVectorClass<TechnoClass *> unknown_list_00a76700;    // 0x00A76700
};
#include "shared/gscreen.hpp"

void __cdecl Debug_Printf(char const *format, ...);     // 0x004068F0

// The tactical area origin (shared/sidebar.hpp).
extern int unknown_int_839630;
extern int unknown_int_839634;

class PlanningNodeClass;
class PlanningBranchClass;
class PlanningTokenClass;

// One techno's part in a node (0x10 bytes, constructor 0x006107E0).
//   +0x00 TechnoClass *Owner, +0x04 EventClass *Event (its own copy),
//   +0x08 int BranchIndex (-1, or the node branch it counts in),
//   +0x0C bool (counted in the node's own branch)
class PlanningMemberClass {
public:
    PlanningMemberClass();                      // 0x006107E0

    void Set_Owner(TechnoClass *owner);         // 0x00610800
    void Set_Event(EventClass *event);          // 0x00610810
    void Set_BranchIndex(int index);            // 0x00610820
    void Set_unknown_0c(bool value);            // 0x00610830
    TechnoClass *Get_Owner() const;             // 0x00610840
    EventClass *Get_Event() const;              // 0x00610850
    int Get_BranchIndex() const;                // 0x00610860
    bool Get_unknown_0c() const;                // 0x00610870

    TechnoClass *Owner;                         // +0x00
    EventClass *Event;                          // +0x04
    int BranchIndex;                            // +0x08
    bool unknown_0c;                            // +0x0C
};

// A planned order of a node (0x78 bytes, constructor 0x00610880): the event
// shared by Count members and an int. Every node has its own at +0x38 and
// a list of further branches; the vector instances name the class.
class PlanningBranchClass {
public:
    PlanningBranchClass();                                     // 0x00610880

    void Set_Event(EventClass const &event);                  // 0x006108A0
    void Set_Count(int value);                                // 0x006108C0
    void Set_unknown_74(int value);                           // 0x006108D0
    void Clear_Count();                                       // 0x006108E0
    int Increment_Count();                                   // 0x006108F0
    int Decrement_Count();                                   // 0x00610900
    EventClass Get_Event() const;                             // 0x00610910
    int Get_Count() const;                                    // 0x00610930
    int Get_unknown_74() const;                               // 0x00610940
    CoordStruct Coord() const;                                // 0x00610950

    EventClass Event;                                         // +0x00
    char unknown_6f;
    int Count;                                                // +0x70
    int unknown_74;                                           // +0x74
};

// The payload of a type-4 (mission) event as the planning code reads it:
// three object references (hypothesis; compare shared/techno.hpp's
// UnknownSlot268Arg view of the same record).
#pragma pack(push, 1)
struct PlanningEventTargets {
    unsigned char Type;                 // +0x00
    char unknown_01[0x0C - 0x01];
    unsigned char unknown_0c;           // +0x0C (2 -> 0x1D in 0x00611440)
    char unknown_0d;
    UnknownTarget Target_0e;            // +0x0E
    UnknownTarget Target_13;            // +0x13
    UnknownTarget Target_18;            // +0x18
};
#pragma pack(pop)

// The view pixel of a coordinate: the tactical view's pixel plus the
// tactical area's origin (0x006107A0).
Point2D __fastcall Planning_Coord_Pixel(CoordStruct const &coord);
// The tactical view rectangle (0x006F1F30, shared/display.hpp).
Rect __fastcall Unknown_006F1F30();
// Grows a rectangle by amount on every side (shrinks it for a negative one;
// a rectangle that would vanish becomes empty) (0x00612570).
void __fastcall Planning_Inflate(Rect &rect, int amount);
// A size x size rectangle centred on (x, y) (0x006112D0).
Rect __fastcall Planning_Centered_Rect(int size, Point2D center);

// The coordinate an event points at ((-1, -1, -1) without one; 0x00610980).
CoordStruct __fastcall Planning_Event_Coord(EventClass const &event);

// A planned waypoint (0xB8 bytes, constructor 0x00610A80, destructor
// 0x00610AF0).
//   +0x00 DynamicVectorClass<PlanningMemberClass *> Members
//   +0x18 int (the event's +0x03 when made from an event)
//   +0x1C bool IsQueued (in unknown_list_00a76758)
//   +0x20 DynamicVectorClass<PlanningBranchClass *> Branches
//   +0x38 PlanningBranchClass Action
//   +0xB0, +0xB4 int (-1)
class PlanningNodeClass {
public:
    PlanningNodeClass(int unknown_18);                        // 0x00610A80
    ~PlanningNodeClass();                                     // 0x00610AF0

    int Index_For(TechnoClass *techno);                       // 0x00610C30
    PlanningNodeClass *Previous(TechnoClass *techno);         // 0x00610C60
    PlanningNodeClass *Next(TechnoClass *techno);             // 0x00610CE0
    void Add_Member(TechnoClass *techno, EventClass const &event);   // 0x00610D60
    void Remove_Member(TechnoClass *techno);                  // 0x00610E70
    int Member_Index(TechnoClass *techno) const;              // 0x00611050
    TechnoClass *Member_Owner(int index) const;               // 0x00611090
    EventClass Member_Event(int index) const;                 // 0x006110A0
    EventClass Event_For(TechnoClass *techno) const;          // 0x006110D0
    bool Has_Member(TechnoClass *techno) const;               // 0x00611120
    HouseClass *House() const;                                // 0x00611170
    CoordStruct Coord() const;                                // 0x00611180
    Point2D Pixel() const;                                    // 0x006111C0
    int Is_At_Pixel(Point2D point) const;                      // 0x00611230
    int Is_At(CoordStruct coord) const;                        // 0x00611310
    ::Rect Rect() const;                                      // 0x00611360
    int Is_In_Loop();                                        // 0x006113F0
    void unknown_611440();                                    // 0x00611440
    PlanningMemberClass *Member_For(TechnoClass *techno) const;   // 0x00611470
    int Branch_Count() const;                                 // 0x006114C0
    bool Has_Branch_Members() const;                          // 0x006114D0
    int unknown_6114e0() const;                              // 0x006114E0
    TechnoClass *Branch_Owner(int index) const;               // 0x00611500
    TechnoClass *First_Counted_Owner() const;                 // 0x00611530
    PlanningBranchClass *Branch_At(int index) const;          // 0x00611560
    PlanningBranchClass *Branch_For(TechnoClass *techno) const;   // 0x00611570
    PlanningBranchClass *Own_Branch();                        // 0x006115C0
    CoordStruct Branch_Coord(int index) const;                // 0x006115D0
    CoordStruct Own_Branch_Coord() const;                     // 0x00611610
    Point2D Branch_Pixel(int index) const;                    // 0x00611640
    Point2D Own_Branch_Pixel() const;                         // 0x006116B0
    void Set_Queued();                                        // 0x00611710
    bool Is_Queued() const;                                   // 0x00611720
    void unknown_611730();                                    // 0x00611730
    void unknown_611770();                                    // 0x00611770
    int unknown_611a80(TechnoClass *techno);                  // 0x00611A80
    void Dump() const;                                        // 0x006118E0
    void unknown_611bd0(PlanningMemberClass *member);         // 0x00611BD0
    void unknown_611e20(PlanningMemberClass *member);         // 0x00611E20
    void unknown_611ee0();                                    // 0x00611EE0
    bool Is_Loop_Start(TechnoClass *techno);                  // 0x00611F60
    void unknown_611fa0(PlanningMemberClass *member);         // 0x00611FA0
    void unknown_611fd0();                                    // 0x00611FD0
    void unknown_612090();                                    // 0x00612090
    void unknown_6120c0();                                    // 0x006120C0
    void Draw_Marker(int color);                              // 0x006120F0
    void Fill_Marker(int color);                              // 0x00612230
    void Draw_Marker_Outline(int color);                      // 0x00612420
    ::Rect Outer_Rect() const;                                // 0x00612B90
    ::Rect Outer_Rect2() const;                               // 0x00612C30
    void unknown_612b50(bool all);                             // 0x00612B50

    DynamicVectorClass<PlanningMemberClass *> Members;        // +0x00
    int unknown_18;                                           // +0x18
    bool IsQueued;                                            // +0x1C
    DynamicVectorClass<PlanningBranchClass *> Branches;       // +0x20
    PlanningBranchClass Branch;                               // +0x38
    int unknown_b0;                                           // +0xB0
    int unknown_b4;                                           // +0xB4

    static DynamicVectorClass<PlanningNodeClass *> unknown_list_00a76758;   // 0x00A76758 (queued)
    static DynamicVectorClass<PlanningNodeClass *> unknown_list_00a76628;   // 0x00A76628
    static DynamicVectorClass<PlanningNodeClass *> unknown_list_00a766d8;   // 0x00A766D8
};

// A techno's planning token (0x9C bytes, constructor 0x00612CC0; the
// techno's +0x408, shared/techno.hpp's UnknownTechno408): its path of nodes,
// which may close into a loop of LoopLength nodes from LoopStart.
//   +0x00 TechnoClass *Owner, +0x04 DynamicVectorClass<PlanningNodeClass *>
//   Nodes, +0x1C bool, +0x1D EventClass, +0x8C int (the first node's index,
//   -1), +0x90 int LoopLength, +0x94 int LoopStart (-1), +0x98/+0x99 bool
class PlanningTokenClass {
public:
    PlanningTokenClass(TechnoClass *owner);                   // 0x00612CC0

    // The node at index, wrapping into the loop past the end; 0 outside
    // (expanded inline by its callers).
    PlanningNodeClass *Node_At(int index) const
    {
        int count = Nodes.Count();
        if (!count) {
            return 0;
        }
        if (index >= count) {
            if (LoopStart <= 0 && LoopStart != 0) {
                return 0;
            }
            index = (index - LoopStart) % LoopLength + LoopStart;
        }
        if (index < 0 || index >= count) {
            return 0;
        }
        return Nodes[index];
    }

    // The last node of the path, or 0 (expanded inline by its callers).
    PlanningNodeClass *Last_Node() const
    {
        int index = Nodes.Count() - 1;
        if (index < 0) {
            return 0;
        }
        return Nodes[index];
    }

    TechnoClass *Owner;                                       // +0x00
    DynamicVectorClass<PlanningNodeClass *> Nodes;            // +0x04
    bool unknown_1c;                                          // +0x1C
    EventClass Event;                                         // +0x1D
    int unknown_8c;                                           // +0x8C
    int LoopLength;                                           // +0x90
    int LoopStart;                                            // +0x94
    bool unknown_98;                                          // +0x98
    bool unknown_99;                                          // +0x99

    static DynamicVectorClass<PlanningTokenClass *> unknown_list_00a76738;   // 0x00A76738
};

// The planning token of a techno (TechnoClass +0x408).
inline PlanningTokenClass *Planning_Token(TechnoClass *techno)
{
    return (PlanningTokenClass *)techno->unknown_6d1430();
}

// Nodes the planning mode remembers (0x00A7678C, 0x00A766F8, 0x00A766B0;
// cleared when that node is destroyed). Names are hypotheses.
extern PlanningNodeClass *unknown_node_a7678c;
extern PlanningNodeClass *unknown_node_a766f8;
extern PlanningNodeClass *unknown_node_a766b0;

#endif
