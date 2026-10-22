// BuildingClass: a structure (Building.CPP, 0x00438500-0x00454CEF; RTTI
// vtables 0x0079CBBC primary (293 slots: TechnoClass's 280 and 13 new),
// 0x0079CBA0 IRTTITypeInfo at +4, 0x0079CB98 INoticeSink at +8, 0x0079CB90
// INoticeSource at +0xC).
//
// Layout (constructor 0x00438CE0, NoInitClass constructor 0x00438C20,
// destructor 0x00439240, Load 0x0044EF90, Save 0x0044F2F0; Size_Of returns
// 0x5E0). Names are hypotheses unless they follow from the code:
//   +0x418  BuildingTypeClass *Type    the constructor's first argument
//   +0x41C  owned object (deleted by the destructor), swizzled
//   +0x420, +0x448, +0x4D8, +0x5A0  frame timers
//   +0x454  ObjectClass *[18], +0x49C ObjectClass *[8] (cleared, swizzled;
//           the destructor calls slot 60 on each of the eight)
//   +0x4C0  three swizzled pointers
//   +0x4E8  owned object (0x00537560 detaches it; deleted by the destructor)
//   +0x4F4  UnknownStage
//   +0x50C  Rect (unknown_static_rect), +0x51C CoordStruct
//   +0x53C, +0x554  DynamicVectorClass<InfantryClass *> (saved by count)
//   +0x570, +0x584  UnknownAudioController
//   +0x5C4  short (1000), +0x5C7 char (-1)
//   +0x5CC  CoordStruct (cleared by the constructor body)
// Every building joins Buildings (0x00A40AF8), the lists at 0x00AC0C80 and
// 0x00AC0BF8, and the techno index at 0x00ABFF58 (keyed by Fetch_ID).
#ifndef RA2_BUILDING_HPP
#define RA2_BUILDING_HPP

// The full class: shared/techno.hpp declares only a stub without this.
#define RA2_BUILDING_FULL
#include "shared/techno.hpp"
#include "shared/building_type.hpp"
#include "shared/super.hpp"
#include "shared/rect.hpp"

class InfantryClass;
class BuildingClass;

extern bool unknown_flag_a40958;        // 0x00A40958
extern bool unknown_flag_a3d340;        // 0x00A3D340 (slot 39)
extern int unknown_a40774;              // 0x00A40774 (shared/bullet.hpp, shared/sidebar.hpp)

// An ID-to-object index like IndexClass (shared/ini_class.hpp) but without
// the last-hit archive lookup and with a hand-written binary search
// (Increase_Table_Size 0x0041B900, Search_For_Node 0x0041B990 and the qsort
// comparison 0x0041BA10 are kept in another unit; names hypotheses).
template<class INDEX, class T>
class UnknownIndexClass {
public:
    struct NodeElement {
        NodeElement() {}
        INDEX ID;
        T Data;
    };

    bool Increase_Table_Size(int amount);
    bool Add_Index(INDEX const &id, T const &data)
    {
        if (IndexCount + 1 > IndexSize) {
            if (!Increase_Table_Size(IndexSize == 0 ? 10 : IndexSize)) {
                return false;
            }
        }
        IndexTable[IndexCount].ID = id;
        IndexTable[IndexCount].Data = data;
        IndexCount++;
        IsSorted = false;
        return true;
    }
    bool Remove_Index(INDEX const &id)
    {
        int found_index = -1;
        NodeElement const *node = Search_For_Node(id);
        if (node != 0) {
            found_index = node - IndexTable;
        }
        if (found_index != -1) {
            for (int index = found_index + 1; index < IndexCount; index++) {
                IndexTable[index - 1] = IndexTable[index];
            }
            IndexCount--;
            NodeElement empty;
            empty.ID = 0;
            empty.Data = 0;
            IndexTable[IndexCount] = empty;
            Invalidate_Archive();
            return true;
        }
        return false;
    }
    void Invalidate_Archive() { Archive = 0; }
    NodeElement const *Search_For_Node(INDEX const &id);  // 0x0041B990

    NodeElement *IndexTable;        // +0x00
    int IndexCount;                 // +0x04
    int IndexSize;                  // +0x08
    bool IsSorted;                  // +0x0C
    NodeElement const *Archive;     // +0x10
};

template<class INDEX, class T>
bool UnknownIndexClass<INDEX, T>::Increase_Table_Size(int amount)
{
    if (amount >= 0) {
        NodeElement *table = new NodeElement[IndexSize + amount];
        if (table != 0) {
            for (int index = 0; index < IndexCount; index++) {
                table[index] = IndexTable[index];
            }
            delete[] IndexTable;
            IndexTable = table;
            IndexSize += amount;
            Archive = 0;
            return true;
        }
    }
    return false;
}

// The sum of two cell offsets (an inline helper slots 264-266 expand;
// Point2D's own operator+ is out of line).
inline Point2D Point_Sum(Point2D const &a, Point2D const &b)
{
    return Point2D(a.X + b.X, a.Y + b.Y);
}

// The cell at a cell position, taken by value (slots 160/161 copy the
// position into the argument; shared/map_cell_view.hpp's Map_Cell takes a
// reference).
class CellClass;
inline CellClass &Cell_At(CellStruct cell)
{
    return *(CellClass *)unknown_map_8324e0.Unknown_00548070(cell);
}

// The distance between two coordinates (an inline helper; hypothesis:
// Westwood's Distance(); slot 281 and Receive_Message expand it).
double __cdecl unknown_sqrt_4ba410(double value);     // 0x004BA410 (shared/unknown_geometry.hpp)
inline int Coord_Distance(CoordStruct const &a, CoordStruct const &b)
{
    CoordStruct d(a.X - b.X, a.Y - b.Y, a.Z - b.Z);
    return (int)unknown_sqrt_4ba410((double)d.X * d.X + (double)d.Z * d.Z + (double)d.Y * d.Y);
}

// A foot object's member BuildingClass reads (a view until shared/foot.hpp
// is installed): +0x494, a destination (cell or object; hypothesis).
struct UnknownBuildingFootView : TechnoClass {
    char unknown_418[0x494 - 0x418];
    AbstractClass *unknown_494;             // +0x494
};
// A unit's type (a view until shared/unit.hpp is installed).
class UnitTypeClass;
struct UnknownBuildingUnitView : TechnoClass {
    char unknown_418[0x5AC - 0x418];
    UnitTypeClass *Type;                    // +0x5AC
};

// The techno index keyed by Fetch_ID (0x00ABFF58; its constructor runs at
// 0x006B5440).
extern UnknownIndexClass<long, TechnoClass *> unknown_techno_index_abff58;

// The owned object at +0x4E8 (detached by 0x00537560, then deleted).
class UnknownBuilding4E8 : public AbstractClass {
public:
    void unknown_537560(int arg);       // 0x00537560
};

extern "C" GUID const CLSID_BuildingClass;  // 0x007A1C10

class BuildingClass : public TechnoClass {
public:
    BuildingClass(BuildingTypeClass *type, HouseClass *house);         // 0x00438CE0
    BuildingClass(NoInitClass const &noinit);                         // 0x00438C20
    virtual ~BuildingClass();                                         // 0x00439240

    virtual HRESULT __stdcall GetClassID(GUID *clsid)                 // slot 3 0x00453C00 (inline)
    {
        if (clsid == 0) {
            return E_POINTER;
        }
        *clsid = CLSID_BuildingClass;
        return S_OK;
    }
    virtual HRESULT __stdcall Load(IStream *stream);                  // slot 5 0x0044EF90
    virtual HRESULT __stdcall Save(IStream *stream, BOOL clear_dirty);    // slot 6 0x0044F2F0
    virtual void Init();                                              // slot 9 0x0043F840
    virtual void Detach(AbstractClass *target, bool all = true);      // slot 10 0x00449E40
    virtual int Kind_Of() const { return 6; }                         // slot 11 0x00453C40 (inline)
    virtual int Size_Of() const { return sizeof(BuildingClass); }     // slot 12 0x00453BF0 (inline)
    virtual void Compute_CRC(WWCRCEngine &crc) const;                 // slot 13 0x0044F3C0
    virtual CoordStruct Center_Coord() const;                         // slot 18 0x00444080
    virtual CoordStruct unknown_slot19(TechnoClass *techno) const;    // slot 19 0x00444340
    virtual void AI();                                                // slot 23 0x0043C930
    virtual int unknown_slot25(bool arg1, int arg2);                   // slot 25 0x0044F600
    virtual void *unknown_slot26();                                   // slot 26 0x0044C5A0
    virtual int unknown_slot27(CellStruct const *cell, bool arg2, int arg3);         // slot 27 0x00443BA0
    virtual int unknown_slot28(ObjectClass *object, int arg2);        // slot 28 0x004438A0
    virtual bool unknown_slot31();                                    // slot 31 0x004527E0
    virtual ObjectTypeClass *Class_Of() const { return Type; }        // slot 33 0x00453C60 (inline)
    virtual wchar_t const *unknown_slot35() { return Type->UIName; }  // slot 35 0x00453C50 (inline)
    virtual bool unknown_slot36();                                    // slot 36 0x0044D8C0
    virtual bool unknown_slot37();                                    // slot 37 0x00445430
    virtual bool unknown_slot39();                                    // slot 39 0x0044A930
    virtual CoordStruct unknown_slot40();                              // slot 40 0x0044B430
    virtual CoordStruct unknown_slot41(int arg1) const;               // slot 41 0x004440E0
    virtual CoordStruct unknown_slot42() const;                       // slot 42 0x00453C70 (Coord less 128 in X and Y; best draft 47%)
    virtual CoordStruct unknown_slot43(int arg1);                   // slot 43 0x0044EA30
    virtual CoordStruct unknown_slot44(int arg1);                     // slot 44 0x0044A9A0
    virtual int unknown_slot45() const;                               // slot 45 0x00445380
    virtual bool unknown_slot52();                                     // slot 52 0x00442060
    virtual bool unknown_slot53(CoordStruct const *coord, int dir);    // slot 53 0x0043D3A0
    virtual void unknown_slot54(bool arg1);                            // slot 54 0x0044A080
    virtual void unknown_slot58(CoordStruct const &coord);                             // slot 58 0x0044EED0
    virtual void unknown_slot59(CoordStruct const &coord);                             // slot 59 0x0044EF30
    virtual int unknown_slot62(TechnoClass *techno);                   // slot 62 0x00440520
    virtual bool unknown_slot63(Rect *bounds, bool arg2, bool arg3);  // slot 63 0x0043A200
    virtual void unknown_slot67(int arg1, int arg2);                  // slot 67 0x0043A5E0
    virtual void unknown_slot68(int arg1, int arg2);                  // slot 68 0x0043A380
    virtual bool unknown_slot71(int arg1);                            // slot 71 0x0043BFC0
    virtual Rect unknown_slot73();                                    // slot 73 0x00450DD0
    virtual void unknown_slot74(int arg1);                            // slot 74 0x004519D0
    virtual bool unknown_slot77(int arg1, int arg2, int arg3, int arg4);  // slot 77 0x0043FFE0
    virtual bool unknown_slot78(int arg1, int arg2, int arg3);        // slot 78 0x0043FD30
    virtual void unknown_slot79(int arg1);                            // slot 79 0x00452060
    virtual void unknown_slot82(int arg1);                            // slot 82 0x00452E60
    virtual int unknown_slot86(int *damage, int distance, WarheadTypeClass *warhead, TechnoClass *source, bool forced, int arg6);  // slot 86 0x0043EE70
    virtual int unknown_slot95(int arg1, int arg2, int arg3);         // slot 95 0x004397F0
    virtual bool unknown_slot96(HouseClass *house);                   // slot 96 0x00448FE0
    virtual void unknown_slot97(int arg1);                            // slot 97 0x00443680
    virtual void unknown_slot98(int arg1);                            // slot 98 0x004437A0
    virtual int unknown_slot101(int arg1, int arg2, int arg3, int arg4, int arg5);   // slot 101 0x004453B0
    virtual bool unknown_slot122();                                   // slot 122 0x0044F3B0
    virtual int unknown_slot126();                                    // slot 126 0x00446920
    virtual int unknown_slot127();                                    // slot 127 0x00447240
    virtual int unknown_slot129();                                    // slot 129 0x00445620
    virtual int unknown_slot130();                                    // slot 130 0x00445940
    virtual int unknown_slot131();                                    // slot 131 0x00447250
    virtual int unknown_slot137();                                    // slot 137 0x00449290
    virtual int unknown_slot139();                                    // slot 139 0x00445950
    virtual int unknown_slot140();                                    // slot 140 0x00445B30
    virtual int unknown_slot141();                                    // slot 141 0x00447260
    virtual int unknown_slot142();                                    // slot 142 0x00448400
    virtual int unknown_slot143();                                    // slot 143 0x004499D0
    virtual bool unknown_slot153();                                   // slot 153 0x00450F50
    virtual bool unknown_slot160();                                     // slot 160 0x00452940
    virtual bool unknown_slot161();                                     // slot 161 0x00452A90
    virtual UnknownFacingDir unknown_slot162();                        // slot 162 0x004425A0
    virtual int unknown_slot166();                                    // slot 166 0x00449110
    virtual int unknown_slot170(int arg1, int arg2);                  // slot 170 0x0043B7E0
    virtual int unknown_slot172();                                    // slot 172 0x0044C520
    virtual void unknown_slot173();                                   // slot 173 0x004528C0
    virtual int unknown_slot176();                                    // slot 176 0x0043B7A0
    virtual CoordStruct unknown_slot181(int arg1);                  // slot 181 0x0044EBF0
    virtual UnknownFacingDir unknown_slot183();                        // slot 183 0x004491E0
    virtual int unknown_slot184();                                    // slot 184 0x00449FB0
    virtual int unknown_slot190(int arg1);                            // slot 190 0x00452220
    virtual bool unknown_slot195();                                   // slot 195 0x00450360
    virtual void unknown_slot216(int arg1);                            // slot 216 0x00449170
    virtual int unknown_slot218(AbstractClass *target, int weapon, int arg3);        // slot 218 0x004443B0
    virtual AbstractClass *unknown_slot219(int arg1, CoordStruct const *coord, int arg3); // slot 219 0x00442650
    virtual void unknown_slot220(AbstractClass *target);               // slot 220 0x00440450
    virtual bool unknown_slot222(int arg1, int arg2);                  // slot 222 0x00444660
    virtual WeaponStruct *unknown_slot231(int index);                 // slot 231 0x0044D980
    virtual bool unknown_slot232();                                   // slot 232 0x0044D9D0
    virtual int unknown_slot234(int arg1);                            // slot 234 0x0044FB50
    virtual int unknown_slot254(int arg1);                            // slot 254 0x004521B0
    virtual void unknown_slot260(AbstractClass *target, int arg2);     // slot 260 0x00450F00
    virtual bool unknown_slot261(AbstractClass *target, bool arg2);     // slot 261 0x004490B0
    virtual void unknown_slot264();                                   // slot 264 0x00451800
    virtual void unknown_slot265();                                   // slot 265 0x00451860
    virtual void unknown_slot266();                                   // slot 266 0x004518C0

    // New virtuals (slots 280-292); parameters from ret N, placeholders.
    virtual int unknown_slot280(int arg1, int arg2);                  // slot 280 0x0044A400
    virtual int unknown_slot281(ObjectClass *object);                 // slot 281 0x004442B0 (distance)
    virtual int unknown_slot282();                                    // slot 282 0x004426D0
    virtual int unknown_slot283();                                    // slot 283 0x00441EB0
    virtual void unknown_slot284(Point2D const &point, Rect const &bounds);  // slot 284 0x0043ABD0 (draws; ret 8)
    virtual UnknownFacingDir unknown_slot285(AbstractClass *target);  // slot 285 0x0043BBD0 (ret 8: the direction to a target)
    virtual int unknown_slot286(int arg1, int arg2, int arg3, int arg4);  // slot 286 0x0043E270
    virtual int unknown_slot287();                                    // slot 287 0x00444580
    virtual int unknown_slot288(int arg1);                            // slot 288 0x00450550
    virtual int unknown_slot289(int arg1);                            // slot 289 0x00450400
    virtual int unknown_slot290(int arg1);                            // slot 290 0x004507B0
    virtual int unknown_slot291(int arg1);                            // slot 291 0x004506B0
    virtual int unknown_slot292();                                    // slot 292 0x0044D3D0

    bool unknown_44d880();                                            // 0x0044D880 (not a gate, or a gate in mission 24 whose +0x2A8 is done)
    int unknown_452800();                                             // 0x00452800 (SuperWeapon, or -1 while its AuxBuilding is missing)
    int unknown_452860();                                             // 0x00452860 (the same for SuperWeapon2)
    // The techno's +0x1A0/+0x1A4 pair as a cell offset (hypothesis: its map cell).
    Point2D const &unknown_cell_1a0() const { return *(Point2D const *)&unknown_1a0; }
    void unknown_44ca60(char const *name, int index, int damaged, int arg4, int arg5);  // 0x0044CA60 (starts the animation of an Anims index; hypothesis)
    void unknown_44cce0(AbstractClass *anim);                         // 0x0044CCE0 (Detach, for an animation not in unknown_49c)
    void unknown_443d60(bool arg1);                                   // 0x00443D60 (Receive_Message 3 passes true)
    int unknown_4532f0();                                             // 0x004532F0 (TechnoClass slot 168)
    void unknown_44d070(int damaged);                                 // 0x0044D070 (TechnoClass slot 233: health at or below the rules' +0x1368)
    void unknown_4397c0();                                            // 0x004397C0 (slot 60 on each of unknown_49c, then clears them)
    void unknown_44cfd0(int index);                                   // 0x0044CFD0 (-2: all of unknown_454)

    BuildingTypeClass *Type;                // +0x418
    AbstractClass *unknown_41c;             // +0x41C (owned; swizzled)
    CDTimerClass<FrameTimerClass> unknown_420;  // +0x420
    int unknown_42c;                        // +0x42C (-1)
    int unknown_430;                        // +0x430 (-1)
    int unknown_434;                        // +0x434
    AbstractClass *unknown_438;             // +0x438 (swizzled)
    int unknown_43c;                        // +0x43C (compared with Strength)
    AbstractClass *unknown_440;             // +0x440 (swizzled)
    AbstractClass *unknown_444;             // +0x444 (swizzled)
    CDTimerClass<FrameTimerClass> unknown_448;  // +0x448
    AbstractClass *unknown_454[18];         // +0x454 (swizzled)
    ObjectClass *unknown_49c[8];            // +0x49C (swizzled)
    bool unknown_4bc;                       // +0x4BC
    TechnoTypeClass *unknown_4c0[3];        // +0x4C0 (swizzled; unknown_5c6 of them are used)
    int unknown_4cc;                        // +0x4CC (-1)
    int unknown_4d0;                        // +0x4D0 (-1)
    AbstractClass *unknown_4d4;             // +0x4D4 (swizzled)
    CDTimerClass<FrameTimerClass> unknown_4d8;  // +0x4D8
    int unknown_4e4;                        // +0x4E4
    UnknownBuilding4E8 *unknown_4e8;        // +0x4E8 (owned)
    int unknown_4ec;                        // +0x4EC
    int unknown_4f0;                        // +0x4F0
    UnknownStage unknown_4f4;               // +0x4F4
    Rect unknown_50c;                       // +0x50C (unknown_static_rect)
    CoordStruct unknown_51c;                // +0x51C
    Point2D unknown_528;                    // +0x528 (from the object at 0x0083996C +0xB0; slot 73)
    bool unknown_530;                       // +0x530 (true)
    bool unknown_531;                       // +0x531
    int unknown_534;                        // +0x534
    bool unknown_538;                       // +0x538
    bool unknown_539;                       // +0x539
    DynamicVectorClass<InfantryClass *> unknown_53c;    // +0x53C
    DynamicVectorClass<InfantryClass *> unknown_554;    // +0x554
    int unknown_56c;                        // +0x56C
    UnknownAudioController unknown_570;     // +0x570
    UnknownAudioController unknown_584;     // +0x584
    bool unknown_598;                       // +0x598
    bool unknown_599;                       // +0x599
    bool unknown_59a;                       // +0x59A
    bool unknown_59b;                       // +0x59B
    bool unknown_59c;                       // +0x59C
    CDTimerClass<FrameTimerClass> unknown_5a0;  // +0x5A0
    bool unknown_5ac;                       // +0x5AC (true)
    bool unknown_5ad;                       // +0x5AD (slot 122 tests it)
    bool unknown_5ae;                       // +0x5AE
    bool unknown_5af;                       // +0x5AF
    bool unknown_5b0;                       // +0x5B0
    bool unknown_5b1;                       // +0x5B1
    bool unknown_5b2;                       // +0x5B2
    bool unknown_5b3;                       // +0x5B3
    bool unknown_5b4;                       // +0x5B4
    bool unknown_5b5;                       // +0x5B5
    bool unknown_5b6;                       // +0x5B6
    bool unknown_5b7;                       // +0x5B7
    bool unknown_5b8;                       // +0x5B8
    bool unknown_5b9;                       // +0x5B9
    bool unknown_5ba;                       // +0x5BA (true)
    char unknown_5bb;                       // +0x5BB
    char unknown_5bc;                       // +0x5BC (a cloak radius in cells, or 1)
    char unknown_5bd;                       // +0x5BD (a count; slot 25 compares it with 5 and 10)
    int unknown_5c0;                        // +0x5C0
    short unknown_5c4;                      // +0x5C4 (1000)
    char unknown_5c6;                       // +0x5C6 (count of unknown_4c0)
    char unknown_5c7;                       // +0x5C7 (-1)
    int unknown_5c8;                        // +0x5C8
    CoordStruct unknown_5cc;                // +0x5CC
    int unknown_5d8;                        // +0x5D8
    int unknown_5dc;                        // +0x5DC
};

// Every infantry (0x00A35E48; shared/infantry.hpp in the Infantry work) and
// the one infantry member BuildingClass slot 173 reads (a view until
// infantry.hpp is installed).
extern DynamicVectorClass<InfantryClass *> unknown_InfantryClass_list_00a35e48;
struct UnknownBuildingInfantryView : TechnoClass {
    char unknown_418[0x494 - 0x418];
    ObjectClass *unknown_494;               // +0x494 (the building it heads for; hypothesis)
};

// Every building (0x00A40AF8).
extern DynamicVectorClass<BuildingClass *> unknown_BuildingClass_list_00a40af8;
extern DynamicVectorClass<AbstractClass *> unknown_abstracts_ac0c80;    // 0x00AC0C80

#endif
