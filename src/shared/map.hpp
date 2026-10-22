// MapClass: the cell map layer of the screen chain (Map.cpp, 0x00547930 to the
// template COMDATs before 0x0056CEF0; RTTI vtable 0x007A593C, 30 slots),
// derived from GScreenClass.
//
// Layout from the constructors 0x00547960 / 0x00547A60, the destructor
// 0x00547B90, One_Time 0x005480D0 and the cell accessors. Member vector types
// are the RTTI names of the vtables the constructors store:
//   +0x4C  DynamicVectorClass<ZoneConnectionClass>      0x007A59F8
//   +0x88  DynamicVectorClass<SubzoneTrackingStruct>[3] 0x007A59D8
//   +0xD0  DynamicVectorClass<Cell>                     0x0079C5A0
//   +0x134 VectorClass<CellClass *>                     0x007A59B8
//   +0x1158 DynamicVectorClass<Cell>                    0x0079C5A0
// RTTI's "Cell" is the 4-byte cell coordinate (shared/coord.hpp CellStruct:
// VectorClass<Cell>'s constructor allocates 4 bytes per element and runs an
// empty element constructor). Names are hypotheses unless stated; the TS
// MapSize / MapLocalSize naming of +0xE8 / +0xF8 is one too.
// Unrecovered members stay unknown_.
#ifndef RA2_SHARED_MAP_HPP
#define RA2_SHARED_MAP_HPP

#include "shared/gscreen.hpp"
#ifndef VECTOR_IMPLEMENT_ALL
#define VECTOR_IMPLEMENT_ALL
#endif
#include "shared/vector_class.hpp"
#include "shared/cd_timer.hpp"

// Stand-in for CellClass (an AbstractClass: slot 8 of its primary vtable is
// the virtual destructor, as in AbstractClass): only the members the map
// code touches; the first eight slots are placeholders.
class CellClass {
public:
    CellClass();                    // 0x00470F10
    virtual void unknown_slot0();
    virtual void unknown_slot1();
    virtual void unknown_slot2();
    virtual void unknown_slot3();
    virtual void unknown_slot4();
    virtual void unknown_slot5();
    virtual void unknown_slot6();
    virtual void unknown_slot7();
    virtual ~CellClass();           // slot 8 (0x00470E80 is the destructor proper)

    char unknown_04[0x24 - 0x04];
    CellStruct MapCoords;           // +0x24 the cell's own coordinates
    int unknown_28;                 // +0x28
    int unknown_2c;                 // +0x2C cleared by MapClass slot 23
    int unknown_30;                 // +0x30 cleared by MapClass slot 23
    char unknown_34[0x12C - 0x34];
    unsigned int unknown_12c;       // +0x12C flags; bit 3 answers IGameMap::Is_Visible
    void Unknown_004798F0();        // 0x004798F0 (run over every cell by DisplayClass 0x0049E5E0)
    // Whether the cell can be entered (0x00478760; hypothesis: Is_Clear_To_Move).
    bool Unknown_00478760(int speed, bool arg2, bool arg3, int arg4, int arg5, int arg6, bool arg7);
    // An object in the cell near a point, or 0 (0x00471660; hypothesis).
    class ObjectClass *Unknown_00471660(Point2D const &point, int arg2, int arg3);
    void Unknown_004790F0(int arg1, int arg2, int arg3, int arg4, int arg5, int arg6);   // 0x004790F0 (DisplayClass 0x0049E570)
};

// The cell returned for coordinates outside the map (0x00A6F9F8; its
// MapCoords are set to the requested cell). Defined in Map.cpp: dynamic
// initializer 0x00547930, atexit destructor 0x00547950.
extern CellClass unknown_dummy_cell_a6f9f8;

// A connection between two cells' zones (16 bytes; the element constructor
// inlined into VectorClass<ZoneConnectionClass>::VectorClass 0x0056CB90).
struct ZoneConnectionClass {
    ZoneConnectionClass() : From(0, 0), To(0, 0), unknown_08(false), unknown_0c(-1) {}
    CellStruct From;                // +0x00
    CellStruct To;                  // +0x04
    bool unknown_08;                // +0x08
    int unknown_0c;                 // +0x0C -1 when unset
};

// 8-byte element of SubzoneTrackingStruct's list (DynamicVectorClass ID
// 0x0056AAA0 divides by 8); contents unknown.
struct SubzoneConnectionStruct {
    SubzoneConnectionStruct() {}
    int unknown_00;
    int unknown_04;
};

// 0x24-byte element of the three subzone tracking vectors (constructor
// inlined into VectorClass<SubzoneTrackingStruct>::VectorClass 0x0056CC40,
// vector deleting destructor 0x0040AFA0).
struct SubzoneTrackingStruct {
    SubzoneTrackingStruct() : unknown_18(0), unknown_1c(0), unknown_20(0) {}
    DynamicVectorClass<SubzoneConnectionStruct> Connections;    // +0x00
    short unknown_18;               // +0x18
    int unknown_1c;                 // +0x1C
    int unknown_20;                 // +0x20
};

// Key/value element of the map's hash tables (empty constructor).
template <class K, class V>
struct HashObject {
    HashObject() {}
    K Key;
    V Value;
};

// Element comparisons used by the vector ID lookups and operator== (the
// template members are recovered separately; member-wise comparison is a
// hypothesis for the element types that have no recovered operator).
inline bool operator==(CellStruct const &a, CellStruct const &b) { return a.X == b.X && a.Y == b.Y; }
inline bool operator!=(CellStruct const &a, CellStruct const &b) { return !(a == b); }
inline bool operator==(ZoneConnectionClass const &a, ZoneConnectionClass const &b)
{
    return a.From == b.From && a.To == b.To && a.unknown_08 == b.unknown_08 && a.unknown_0c == b.unknown_0c;
}
inline bool operator!=(ZoneConnectionClass const &a, ZoneConnectionClass const &b) { return !(a == b); }
inline bool operator==(SubzoneConnectionStruct const &a, SubzoneConnectionStruct const &b)
{
    return a.unknown_00 == b.unknown_00 && a.unknown_04 == b.unknown_04;
}
inline bool operator!=(SubzoneConnectionStruct const &a, SubzoneConnectionStruct const &b) { return !(a == b); }
inline bool operator==(SubzoneTrackingStruct const &a, SubzoneTrackingStruct const &b)
{
    return a.unknown_18 == b.unknown_18 && a.unknown_1c == b.unknown_1c && a.unknown_20 == b.unknown_20;
}
inline bool operator!=(SubzoneTrackingStruct const &a, SubzoneTrackingStruct const &b) { return !(a == b); }
template <class K, class V>
inline bool operator==(HashObject<K, V> const &a, HashObject<K, V> const &b) { return a.Key == b.Key && a.Value == b.Value; }
template <class K, class V>
inline bool operator!=(HashObject<K, V> const &a, HashObject<K, V> const &b) { return !(a == b); }

// A hash table of HashObject buckets (16 bytes; built by MapClass::One_Time
// with 256 buckets, hash function 0x0054F240 and growth step 20; the
// destructor inlined into MapClass's frees the bucket array).
template <class K, class V>
class HashTableClass {
public:
    HashTableClass(unsigned (__fastcall *hash)(K const &key), int count, int growth)
        : Hash(hash), BucketCount(count), GrowthStep(growth)
    {
        Buckets = new DynamicVectorClass<HashObject<K, V> >[BucketCount];
        for (int index = 0; index < BucketCount; index++) {
            Buckets[index].Set_Growth_Step(growth);
        }
    }
    ~HashTableClass() { delete[] Buckets; }

    DynamicVectorClass<HashObject<K, V> > *Buckets;    // +0x00 BucketCount vectors
    unsigned (__fastcall *Hash)(K const &key);          // +0x04
    int BucketCount;                                    // +0x08
    int GrowthStep;                                     // +0x0C
};

// One of the 256 entries at +0x154 (16 bytes): a frame countdown and a cell.
// The constructors only clear the cell, so the timer is built uninitialized
// (hypothesis: CDTimerClass's NoInitClass form); Init_Clear stops it.
struct UnknownMapEntry154 {
    UnknownMapEntry154() : Timer(NoInitClass()), Cell(0, 0) {}
    CDTimerClass<FrameTimerClass> Timer;    // +0x00 (Started, Timer, DelayTime)
    CellStruct Cell;                        // +0x0C
};

// Hash of a cell key for the map's hash tables (0x0054F240).
unsigned __fastcall Unknown_Hash_0054F240(unsigned const &key);

// Called first by the destructor (no arguments; owners unknown).
void Unknown_00710B50();
void Unknown_00711C70();
void Unknown_006E9670();
void Unknown_006EA130();
// Called by MapClass slot 23 with (0, true) (0x00529710).
void __fastcall Unknown_00529710(int unknown1, bool unknown2);

// Used by MapClass::Init_Clear (owners unknown).
void __cdecl Debug_Printf(char const *format, ...);    // 0x004068F0
void unknown_481fb0();                                  // 0x00481FB0 (shared/ms_engine.hpp)
class Unknown839C6C {
public:
    void Unknown_00776160(int value);                   // 0x00776160 (called with 0xFFFF)
};
extern Unknown839C6C *unknown_839c6c;                   // 0x00839C6C
class Unknown8315B4 {
public:
    void Unknown_00411050(int value);                   // 0x00411050 (called with 0x7F)
};
extern Unknown8315B4 *unknown_8315b4;                   // 0x008315B4
extern CellStruct unknown_cell_a6f238;                  // 0x00A6F238 copied into every +0x154 entry

class MapClass : public GScreenClass {
public:
    MapClass();                                                                 // 0x00547960
    MapClass(NoInitClass const &noinit);                                        // 0x00547A60
    // A cell test with a flag (0x0055A660; radar 0x00630340 passes true).
    bool Unknown_0055A660(CellStruct const &cell, bool flag);
    bool Unknown_0054AAB0(CellStruct const &cell);      // 0x0054AAB0 (a cell test: on the map; hypothesis)
    void Unknown_00529720();        // 0x00529720 (DisplayClass 0x0049E570)
    // A walk over the map's cells: restart (0x0055A550) and next cell, or
    // null at the end (0x0055A490).
    void Unknown_0055A550();
    CellClass *Unknown_0055A490();
    virtual ~MapClass();                                                        // 0x00547B90 (??_G 0x0056A9D0)

    virtual long __stdcall Is_Visible(CellStruct cell);                         // slot 3 0x00547FA0
    virtual void One_Time();                                                    // slot 5 0x005480D0
    virtual void Init_Clear();                                                  // slot 7 0x005482C0
    virtual void unknown_slot22();                                              // slot 22 0x00548370
    virtual void unknown_slot23();                                              // slot 23 0x005483D0
    virtual void unknown_slot24();                                              // slot 24 0x00548490
    virtual void unknown_slot25();                                              // slot 25 0x00559D80
    virtual bool unknown_slot26() { return false; }                             // slot 26 0x0049ED10 (kept in Display.CPP)
    virtual void unknown_slot27();                                              // slot 27 0x0054E300
    virtual void unknown_slot28();                                              // slot 28 0x005484E0
    virtual void unknown_slot29(Rect const &rect);                                      // slot 29 0x00549AE0 (sets the map size; hypothesis)

    // Cell at coord (leptons, 256 per cell), or the dummy cell when off map.
    CellClass &operator[](CoordStruct const &coord);                            // 0x00548000
    // Cell at cell, or the dummy cell when outside the 512 x 512 index range.
    CellClass &operator[](CellStruct const &cell);                              // 0x00548070
    // Whether the cell slot is filled (no range check).
    bool Has_Cell(CellStruct const &cell);                                      // 0x005480B0

    // Isometric coordinate transforms between map and rectangle space
    // (names unknown; the out-of-line copies 0x00547D40, 0x00547DB0,
    // 0x00547E50, 0x00547E90 and 0x00547EE0 have no direct callers).
    Point2D Unknown_00547D40(Point2D const &point);
    Point2D Unknown_00547D70(Point2D const &point);    // 0x00547D40 after adding +0xF8/+0xFC
    Point2D Unknown_00547DB0(Point2D const &point);    // inverse of 0x00547D40
    Point2D Unknown_00547DF0(Point2D const &point);    // 0x00547DB0, then less +0xF8/+0xFC
    CellStruct Unknown_00547E50(CellStruct const &cell);
    CellStruct Unknown_00547E90(CellStruct const &cell);
    CellStruct Unknown_00547EE0(CellStruct const &cell);
    CellStruct Unknown_00547F30(CellStruct const &cell);

    bool unknown_10;                                            // +0x10
    HashTableClass<unsigned int, unsigned int> *unknown_14;     // +0x14 (One_Time)
    int unknown_18[12];                                         // +0x18 cleared by One_Time
    int unknown_48;                                             // +0x48
    DynamicVectorClass<ZoneConnectionClass> ZoneConnections;    // +0x4C
    char *unknown_64;                                           // +0x64 freed by the destructor
    int unknown_68;                                             // +0x68
    char *unknown_6c;                                           // +0x6C freed by the destructor
    int unknown_70;                                             // +0x70
    int unknown_74;                                             // +0x74
    int unknown_78;                                             // +0x78
    HashTableClass<unsigned int, SubzoneConnectionStruct> *unknown_7c[3];      // +0x7C (One_Time)
    DynamicVectorClass<SubzoneTrackingStruct> SubzoneTracking[3];              // +0x88
    DynamicVectorClass<CellStruct> unknown_d0;                  // +0xD0
    Rect MapSize;                                               // +0xE8 (Width +0xF0)
    Rect MapLocalSize;                                          // +0xF8 (X +0xF8, Y +0xFC)
    char unknown_108[0x130 - 0x108];
    int unknown_130;                                            // +0x130
    VectorClass<CellClass *> Cells;                             // +0x134 indexed Y * 512 + X
    int unknown_144;                                            // +0x144 13 after construction
    int MapCellWidth;                                           // +0x148 512 (One_Time)
    int MapCellHeight;                                          // +0x14C 512
    int MapCellTotal;                                           // +0x150 0x40000
    UnknownMapEntry154 unknown_154[256];                        // +0x154
    bool unknown_1154;                                          // +0x1154 counted up by 0x0055ACC0
    DynamicVectorClass<CellStruct> unknown_1158;                // +0x1158
};

#endif
