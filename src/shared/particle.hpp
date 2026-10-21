// ParticleClass: one particle (Particle.cpp, members 0x00608440-0x0060A87E;
// RTTI vtables 0x007A7D5C primary (117 slots), 0x007A7D40 IRTTITypeInfo at
// +4, 0x007A7D38 INoticeSink, 0x007A7D30 INoticeSource).
//
// Layout (from the constructors 0x00608440 and 0x00608980, the destructor
// 0x00608B20 and Load 0x0060A5E0; names are hypotheses):
//   +0x000  ObjectClass (0x98)
//   +0x098  ParticleTypeClass *Class (swizzled; Class_Of returns it)
//   +0x09C  RGBClass Color (from the type's colour, or a random blend)
//   +0x0A0  int unknown_a0, +0x0A4 int unknown_a4, +0x0A8 int unknown_a8
//   +0x0AC..+0x0C0  int unknown_ac..unknown_c0 (0)
//   +0x0C4  float unknown_c4 (-1)
//   +0x0C8, +0x0CC, +0x0D0  int (0)
//   +0x0D4  float Velocity (the type's +0x2CC; hypothesis)
//   +0x0D8  CoordStruct unknown_d8   the constructor's second coordinate
//   +0x0E4  CoordStruct unknown_e4   the first coordinate
//   +0x0F0  CoordStruct unknown_f0   zero
//   +0x0FC  Vector3 unknown_fc       (second - first), normalized
//   +0x108  Vector3 unknown_108      the first coordinate as floats
//   +0x114  ParticleSystemClass *System (swizzled)
//   +0x118  short Lifetime (counts down to the +0x121 flag), +0x11A short
//   +0x11C..+0x121  char/bool fields (+0x120 set by Save, +0x121 "done")
//   size 0x128
// Every particle is in the list at 0x00A35E28.
#ifndef RA2_SHARED_PARTICLE_HPP
#define RA2_SHARED_PARTICLE_HPP

#include "shared/random.hpp"   // before the unit's statics: Random3Class's static members take compiler counter values
#include "shared/object_type.hpp"
#include "shared/rgb_class.hpp"

class ParticleClass;
class ParticleSystemClass;

// Three floats (hypothesis: Westwood's Vector3).
struct Vector3 {
    Vector3() {}
    Vector3(float x, float y, float z) : X(x), Y(y), Z(z) {}
    float X;
    float Y;
    float Z;
};

// The particle type; only the fields particles read are named (layout
// hypothesis; ParticleType.cpp is not recovered).
class ParticleTypeClass : public ObjectTypeClass {
public:
    char unknown_264[0x28C - 0x264];
    RGBClass const *unknown_28c;            // +0x28C colour (first of the colour list; hypothesis)
    char unknown_290[0x298 - 0x290];
    int unknown_298;                        // +0x298
    char unknown_29c[0x2A4 - 0x29C];
    unsigned char unknown_2a4[3];           // +0x2A4 colour A
    unsigned char unknown_2a7[3];           // +0x2A7 colour B
    char unknown_2aa[0x2AC - 0x2AA];
    short unknown_2ac;                      // +0x2AC
    short unknown_2ae;
    int unknown_2b0;                        // +0x2B0
    char unknown_2b4[0x2C4 - 0x2B4];
    char unknown_2c4;                       // +0x2C4
    char unknown_2c5[0x2CC - 0x2C5];
    float unknown_2cc;                      // +0x2CC
    char unknown_2d0[0x2D9 - 0x2D0];
    char unknown_2d9;                       // +0x2D9
    char unknown_2da;                       // +0x2DA
    char unknown_2db;                       // +0x2DB
    char unknown_2dc;                       // +0x2DC
    char unknown_2dd[0x2DF - 0x2DD];
    bool unknown_2df;                       // +0x2DF
    char unknown_2e0[0x2E4 - 0x2E0];
    int BehavesLike;                        // +0x2E4 (0..4: the behaviour routine)
};

// Three words at ParticleClass +0xA0; the constructors clear +0x08, then
// +0x00 (+0x04 is left alone).
struct UnknownParticleA0 {
    UnknownParticleA0()
    {
        unknown_08 = 0;
        unknown_00 = 0;
    }
    UnknownParticleA0(NoInitClass const &noinit) {}
    int unknown_00;
    int unknown_04;
    int unknown_08;
};

extern "C" GUID const CLSID_ParticleClass;    // 0x007A1C70

// A function-local static cell returned by slot 64 (as ObjectClass's).
class ParticleClass : public ObjectClass {
public:
    ParticleClass(ParticleTypeClass *type, CoordStruct const &coord, CoordStruct const &target, ParticleSystemClass *system);   // 0x00608440
    ParticleClass();                                                    // 0x00608980
    ParticleClass(NoInitClass const &noinit) : ObjectClass(noinit), Color(noinit), unknown_a0(noinit) {}   // inline (Load)
    virtual ~ParticleClass();                                           // 0x00608B20

    virtual HRESULT __stdcall GetClassID(GUID *clsid)                   // 0x0060A770 slot 3 (inline)
    {
        if (clsid == 0) {
            return E_POINTER;
        }
        *clsid = CLSID_ParticleClass;
        return S_OK;
    }
    virtual HRESULT __stdcall Load(IStream *stream);                    // 0x0060A5E0 slot 5
    virtual HRESULT __stdcall Save(IStream *stream, BOOL clear_dirty);  // 0x0060A650 slot 6
    virtual int Kind_Of() const { return 0x16; }                        // 0x0060A7C0 slot 11 (inline)
    virtual int Size_Of() const { return sizeof(ParticleClass); }       // 0x0060A7B0 slot 12 (inline)
    virtual int unknown_slot29() const;                                 // 0x0060A5B0 (3)
    virtual ObjectTypeClass *Class_Of() const { return Class; }         // 0x0060A7D0 slot 33 (inline)
    virtual CellStruct const *unknown_slot64(int arg1);                 // 0x0060A550
    virtual void unknown_slot67(int arg1, int arg2);                    // 0x00609D10
    virtual bool unknown_slot71(int arg1);                              // 0x0060A530
    virtual int unknown_slot116();                                      // 0x0060A670 (new)

    void unknown_func_608bb0();                 // 0x00608BB0 behaviour 0
    void unknown_func_609200();                 // 0x00609200 behaviour 4
    void unknown_func_6093a0();                 // 0x006093A0 behaviour 1
    void unknown_func_609540();                 // 0x00609540 behaviour 3
    void unknown_func_609970();                 // 0x00609970 behaviour 2
    void unknown_func_609c90();                 // 0x00609C90 (behaviour by type, then lifetime)

    ParticleTypeClass *Class;               // +0x098
    RGBClass Color;                         // +0x09C
    UnknownParticleA0 unknown_a0;           // +0x0A0
    int unknown_ac;                         // +0x0AC
    int unknown_b0;                         // +0x0B0
    int unknown_b4;                         // +0x0B4
    int unknown_b8;                         // +0x0B8
    int unknown_bc;                         // +0x0BC
    int unknown_c0;                         // +0x0C0
    float unknown_c4;                       // +0x0C4
    int unknown_c8;                         // +0x0C8
    int unknown_cc;                         // +0x0CC
    int unknown_d0;                         // +0x0D0
    float Velocity;                         // +0x0D4
    CoordStruct unknown_d8;                 // +0x0D8
    CoordStruct unknown_e4;                 // +0x0E4
    CoordStruct unknown_f0;                 // +0x0F0
    Vector3 unknown_fc;                     // +0x0FC
    Vector3 unknown_108;                    // +0x108
    ParticleSystemClass *System;            // +0x114
    short Lifetime;                         // +0x118
    short unknown_11a;                      // +0x11A
    char unknown_11c;                       // +0x11C
    char unknown_11d;                       // +0x11D
    char unknown_11e;                       // +0x11E
    char unknown_11f;                       // +0x11F
    bool unknown_120;                       // +0x120
    bool unknown_121;                       // +0x121
    short unknown_122;                      // +0x122
    int unknown_124;                        // +0x124
};

// The list of particles (0x00A35E28; defined by the unit at 0x004D2BA0).
extern DynamicVectorClass<ParticleClass *> unknown_ParticleClass_list_00a35e28;

#endif
