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
    virtual void unknown_slot67(int arg1, int arg2);                // 0x00722530

    ObjectClass *Owner;                         // +0x98
    char unknown_9c[0x134 - 0x9C];
    int *unknown_134;                           // +0x134 (Load points it at +0x138)
    char unknown_138[0x170 - 0x138];
    int unknown_170;                            // +0x170
    char unknown_174[0x19C - 0x174];
    ObjectClass *Target;                        // +0x19C
    FacingClass Facing;                         // +0x1A0
    DynamicVectorClass<CellClass *> Cells;      // +0x1B8
    char unknown_1d0[0x208 - 0x1D0];
};

#endif
