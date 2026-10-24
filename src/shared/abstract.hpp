// AbstractClass: the root of the game-object hierarchy (Abstract.cpp,
// 0x0040FF10-0x004103A5; RTTI vtables 0x0079ADD8 primary, 0x0079ADBC for the
// IRTTITypeInfo base at +4, 0x0079ADB4 INoticeSink at +8, 0x0079ADAC
// INoticeSource at +0xC).
//
// Bases from RTTI: IPersistStream < IPersist < IUnknown (+0), IRTTITypeInfo
// < IUnknown (+4), INoticeSink (+8), INoticeSource (+0xC). The constructors
// store vtables for INoticeSink (0x0079AE44) and INoticeSource (0x0079AE3C)
// before their own, but none for the COM interfaces, so those are novtable.
//
// Layout (from the constructor 0x0040FF10, Save/Load/IsDirty/Fetch_ID):
//   +0x00..+0x0C  four vtable pointers
//   +0x10  long UniqueID      -1 when constructed; Fetch_ID/Create_ID
//   +0x14  three flag bits    cleared when constructed (meaning unknown)
//   +0x18  int unknown_18     0 when constructed
//   +0x1C  long RefCount      0 when constructed; kept across Load
//   +0x20  bool Dirty         IsDirty; cleared by Save(stream, TRUE)
//   size 0x24 (AbstractTypeClass members start at +0x24)
//
// Virtual names follow Westwood's TS/RA2 vocabulary where the behaviour
// agrees (Init, Detach, Kind_Of, Size_Of, Compute_CRC, Owner, Owning_House,
// Center_Coord, AI); the others keep unknown_ names. Hypotheses throughout.
#ifndef RA2_SHARED_ABSTRACT_HPP
#define RA2_SHARED_ABSTRACT_HPP

#include "shared/com_persist.hpp"
// CoordStruct and the per-unit header statics (Abstract.cpp's zero
// coordinate is unknown_geometry_l, 0x00839CA8).
#include "shared/unknown_geometry.hpp"
#include "shared/cd_timer.hpp"

class NoInitClass;
class HouseClass;
class TechnoClass;

// CRC accumulator (hypothesis: Westwood's WWCRCEngine).
class WWCRCEngine {
public:
    void operator()(char datum);                // 0x00493DF0
    void operator()(bool datum);                // 0x00493E80 (stores datum != 0)
    void operator()(short datum);               // 0x00493F10 (FootClass::Compute_CRC)
    void operator()(long datum);                // 0x00493F30
    void operator()(char const *string);        // 0x00493F90
    long operator()(void const *buffer, int length);   // 0x00493FC0
    void operator()(float datum);               // 0x00493F50 (ParticleSystemClass::Compute_CRC; hypothesis)
    void operator()(double datum);              // 0x00493F70 (AnimTypeClass, VoxelAnimTypeClass Compute_CRC; hypothesis)
};

// The save-game pointer fixup service (hypothesis: SwizzleManagerClass).
class SwizzleManagerClass {
public:
    HRESULT __stdcall Swizzle(void **pointer);              // 0x0069FB20
    HRESULT __stdcall Here_I_Am(long id, void *pointer);   // 0x0069FBA0
};
extern SwizzleManagerClass SwizzleManager;     // 0x00ABD868

// Requests the fix-up of a loaded pointer (an inline wrapper; each use is an
// inline expansion in the caller, which counts against /Ob2's per-function
// inline limit).
template<class T>
inline HRESULT Swizzle_Pointer(T *&pointer)
{
    return SwizzleManager.Swizzle((void **)&pointer);
}

// The source of new object IDs (hypothesis; the pointer at 0x00A3D290).
// Hypothesis: the scenario (ScenarioClass): its random generator is at +0x218
// (shared/random.hpp's Random2Class; declared by accessor because including
// random.hpp here renumbers every unit's static initializers: Random3Class's
// static members take compiler counter values), the difficulty at +0x60C
// (Trigger.cpp), the theater at +0x838 (AnimType.cpp).
class Random2Class;
struct CellStruct;
template <class T> class TTimerClass;
class SystemTimerClass;
class CellClass;
// Only the41-byte stride and final value byte are observed by the checkpoint.
struct UnknownScenarioVariable_004B5AB0 { char unknown_00[40]; bool Value; };
typedef char ScenarioVariable_stride_check[(sizeof(UnknownScenarioVariable_004B5AB0)==41)?1:-1];
class UnknownIDSource {
public:
    long Next_ID();                             // 0x00663170 (name hypothesis)
    CellClass *unknown_6631a0(int waypoint);            // 0x006631A0 (the map cell of a waypoint; hypothesis)
    bool unknown_6612c0(unsigned index, bool value);    // 0x006612C0 (sets one of the 50 local variables; returns the old value; hypothesis)
    bool unknown_661560(unsigned index, bool value);    // 0x00661560 (sets one of the 50 global variables; returns the old value; hypothesis)
    CellStruct Get_Waypoint_Location(int waypoint) const;   // 0x00663180 (the cell at +0x632 + 4*waypoint; hypothesis)
    Random2Class &Random() { return *(Random2Class *)((char *)this + 0x218); }   // +0x218
    // The elapsed game-time timer (ApplicationClass slot 7, 0x00426E00; declared by
    // accessor like Random(): the template lives in shared/comm_buffer.hpp).
    TTimerClass<SystemTimerClass> &Elapsed_Time() { return *(TTimerClass<SystemTimerClass> *)((char *)this + 0x614); }   // +0x614

    int unknown_000;                            // +0x000 flags (0x1000: AircraftClass slot 70)
    char unknown_004[0x60C - 0x4];
    int Difficulty;                             // +0x60C (0 easy, 1 normal, 2 hard; hypothesis)
    char unknown_610[0x7C8 - 0x610];
    CDTimerClass<FrameTimerClass> MissionTimer; // +7c8,original countdown
    char unknown_7d4[0x838 - 0x7D4];
    int Theater;                                // +0x838 (theater index; hypothesis)
    char unknown_83c[0x1208 - 0x83C]; // scenario name remains at+83c
    int unknown_1208;
    char unknown_120c[4];
    UnknownScenarioVariable_004B5AB0 Variables[50]; // +1210,value bytes+1238 atstride41
    char unknown_1a12[0x2231 - 0x1A12];
    bool unknown_2231;
    char unknown_2232[6];
    bool unknown_2238;                          // +0x2238 (AITriggerType 0x0041C990: global AI triggers off)
    bool unknown_2239;                          // +0x2239 (PowerClass: shifts the help region5 pixels down)
    char unknown_223a[0x2304 - 0x223A];
    unsigned short unknown_2304;
};
extern UnknownIDSource *unknown_id_source_a3d290;    // 0x00A3D290

// Flags an object or type in its owner's lists (0x006ECB90; hypothesis).
class AbstractClass;
void __fastcall Unknown_006ECB90(AbstractClass *object, bool value);

// The game's run-time type interface (IID {170DAC82-12E4-11D2-8175-006008055BB5}).
struct __declspec(novtable) IRTTITypeInfo : public IUnknown {
    virtual int __stdcall What_Am_I() = 0;      // slot 3
    virtual long __stdcall Fetch_ID() = 0;      // slot 4
    virtual void __stdcall Create_ID() = 0;     // slot 5
};
extern "C" GUID const IID_IRTTITypeInfo;       // 0x007A2020

#include "shared/notice.hpp"

class AbstractClass : public IPersistStream, public IRTTITypeInfo, public INoticeSink, public INoticeSource {
public:
    // IUnknown
    virtual HRESULT __stdcall QueryInterface(GUID const &iid, void **object);   // 0x00410000
    virtual unsigned long __stdcall AddRef();                                    // 0x004100A0
    virtual unsigned long __stdcall Release();                                   // 0x004100B0

    // IPersistStream (Load and Save stay pure but have the bodies derived
    // classes call)
    virtual HRESULT __stdcall IsDirty();                                         // 0x004101F0
    virtual HRESULT __stdcall Load(IStream *stream) = 0;                         // 0x00410120
    virtual HRESULT __stdcall Save(IStream *stream, BOOL clear_dirty) = 0;       // 0x004100C0
    virtual HRESULT __stdcall GetSizeMax(ULARGE_INTEGER *size);                  // 0x00410180

    // IRTTITypeInfo
    virtual int __stdcall What_Am_I();                                           // 0x0040FFB0
    virtual long __stdcall Fetch_ID();                                           // 0x0040FFC0
    virtual void __stdcall Create_ID();                                          // 0x0040FFD0

    // INoticeSink, INoticeSource
    virtual bool INoticeSink_Unknown(int code, int arg);                         // 0x00410320
    virtual void __stdcall INoticeSource_Unknown();                              // 0x00410330

    AbstractClass();                                                             // 0x0040FF10
    AbstractClass(NoInitClass const &noinit);                                    // 0x0040FF60
    virtual ~AbstractClass();                                                    // 0x0040FF90 (slot 8)

    virtual void Init();                                                         // 0x00410210 slot 9
    virtual void Detach(AbstractClass *target, bool all = true);                 // 0x00410220 slot 10
    virtual int Kind_Of() const = 0;                                             // slot 11
    virtual int Size_Of() const = 0;                                             // slot 12
    virtual void Compute_CRC(WWCRCEngine &crc) const;                            // 0x004101B0 slot 13
    virtual int Owner() const;                                                   // 0x00410230 slot 14 (-1)
    virtual HouseClass *Owning_House() const;                                    // 0x00410240 slot 15
    // This object as a techno, or null for other kinds (0x0040DC20).
    TechnoClass *As_Techno();
    virtual int unknown_slot16() const;                                          // 0x00410250
    virtual bool unknown_slot17() const;                                         // 0x004101E0 (true)
    virtual CoordStruct Center_Coord() const;                                    // 0x00410260 slot 18
    virtual CoordStruct unknown_slot19(TechnoClass *techno) const;               // 0x00410290 (Center_Coord)
    virtual bool unknown_slot20() const;                                         // 0x004102C0 (false)
    virtual bool unknown_slot21() const;                                         // 0x004102D0 (false)
    virtual CoordStruct unknown_slot22() const;                                  // 0x004102E0 (Center_Coord)
    virtual void AI();                                                           // 0x00410310 slot 23

    long UniqueID;                  // +0x10
    unsigned char unknown_14_bit0 : 1;  // +0x14
    unsigned char unknown_14_bit1 : 1;
    unsigned char unknown_14_bit2 : 1;
    int unknown_18;                 // +0x18
    long RefCount;                  // +0x1C
    bool Dirty;                     // +0x20
};

#endif
