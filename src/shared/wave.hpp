// WaveClass: a beam weapon effect (Wave.cpp, unit 0x007211B0-0x0072472F;
// RTTI vtables 0x007AECD0 primary, 0x007AECB4 IRTTITypeInfo at +4,
// 0x007AECAC INoticeSink, 0x007AECA4 INoticeSource).
//
// Layout (destructor 0x00721900, Detach 0x00722190, Load 0x007221D0; only
// the members these use; the rest stays unrecovered):
//   +0x98   ObjectClass *unknown_98        (detached)
//   +0x19C  ObjectClass *unknown_19c       (detached)
//   +0x1B8  DynamicVectorClass<CellClass *> Cells   (saved by Save 0x00722330)
//   size 0x208 (Size_Of)
// Every wave is added to Waves (0x00A40BE8).
#ifndef RA2_SHARED_WAVE_HPP
#define RA2_SHARED_WAVE_HPP

#include "shared/object.hpp"
#include "shared/unknown_list_832470.hpp"
#include "shared/map_view.hpp"
#include "shared/techno.hpp"

class WaveClass;
class CellClass;

extern "C" GUID const CLSID_WaveClass;            // 0x007A1C90
extern bool unknown_flag_a40958;                  // 0x00A40958 (shared with bullet.hpp)
extern DynamicVectorClass<WaveClass *> Waves;     // 0x00A40BE8
class Surface;
extern Surface *unknown_surface_83995c;           // 0x0083995C current drawing surface (gscreen.hpp)

class WaveClass : public ObjectClass {
public:
    WaveClass(NoInitClass const &noinit) : ObjectClass(noinit), unknown_134(0), unknown_170(0) {}    // inline (Load)
    virtual ~WaveClass();                                           // 0x00721900

    virtual HRESULT __stdcall GetClassID(GUID *clsid);              // 0x007223A0 slot 3
    virtual HRESULT __stdcall Load(IStream *stream);                // 0x007221D0 slot 5
    virtual HRESULT __stdcall Save(IStream *stream, BOOL clear_dirty);  // 0x00722330 slot 6
    virtual void Detach(AbstractClass *target, bool all = true);    // 0x00722190 slot 10
    virtual int Kind_Of() const { return 0x2B; }                    // 0x007245F0 slot 11 (inline)
    virtual int Size_Of() const { return sizeof(WaveClass); }       // 0x007223E0 slot 12 (inline)
    virtual void AI();                                              // 0x00723220 slot 23
    virtual int unknown_slot29() const { return 3; }                // 0x007223F0 (inline)
    virtual ObjectTypeClass *Class_Of() const { return 0; }         // 0x00722400 slot 33 (inline)
    virtual bool unknown_slot52();                                  // 0x007224D0
    virtual bool unknown_slot53(CoordStruct const *coord, int dir);              // 0x00722410
    void unknown_func_722040(CellStruct const &cell);                         // 0x00722040 (adds a cell to Cells once)
    void unknown_func_721cc0();                                        // 0x00721CC0 (neighbour offsets from the surface stride)
    void unknown_func_721eb0(CoordStruct const &coord);                // 0x00721EB0
    void unknown_func_724200();                                        // 0x00724200
    void unknown_func_7225b0(int arg1, int arg2);                      // 0x007225B0 (draws type 0)
    void unknown_func_722cb0(int arg1, int arg2);                      // 0x00722CB0 (draws types 1 and 2)
    void unknown_func_7232d0();                                        // 0x007232D0 (type 0 step)
    void unknown_func_723340();                                        // 0x00723340 (types 1 and 2 step)
    virtual void unknown_slot67(int arg1, int arg2);                // 0x00722530

    ObjectClass *Owner;                         // +0x98
    int Type;                                   // +0x9C (0 sonic wave; 1 and 2 magnetron/beam waves; hypothesis)
    CoordStruct unknown_a0;                     // +0x0A0 start
    CoordStruct unknown_ac;                     // +0x0AC end
    char unknown_b8[0x11C - 0xB8];
    int unknown_11c;                            // +0x11C frames left (100)
    char unknown_120[0x134 - 0x120];
    int *unknown_134;                           // +0x134 (Load points it at +0x138)
    char unknown_138[0x170 - 0x138];
    int unknown_170;                            // +0x170
    int unknown_174[8];                         // +0x174 screen offsets of the 8 neighbours (Unknown_00721CC0)
    int unknown_194;                            // +0x194 direction (0..7)
    int unknown_198;                            // +0x198 fade (160, counts down by 6)
    ObjectClass *Target;                        // +0x19C
    FacingClass Facing;                         // +0x1A0
    DynamicVectorClass<CellClass *> Cells;      // +0x1B8
    int unknown_1d0;                            // +0x1D0
    int unknown_1d4;                            // +0x1D4
    int unknown_1d8[5];                         // +0x1D8 the offset of the direction, once
    int unknown_1ec[3];                         // +0x1EC twice
    int unknown_1f8[3];                         // +0x1F8 three times
    char unknown_204[0x208 - 0x204];
};

#endif
