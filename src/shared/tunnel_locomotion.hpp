// TunnelLocomotionClass (Tunnel.cpp, 0x006EF9F0-0x006F13DF; RTTI vtables
// 0x007ADC74 IPersistStream, 0x007ADBAC ILocomotion at +4). Size 0x3C.
// Layout from the constructor 0x006EFBE0 and Load 0x006F12F0 (names are
// hypotheses):
//   +0x18  int state (0 idle; 4 underground)
//   +0x1C  CoordStruct destination (from the unit's zero 0x00AC0F30)
//   +0x28  frame timer (restarted by Load), +0x34 int (cleared by Load)
//   +0x38  bool
#ifndef RA2_SHARED_TUNNEL_LOCOMOTION_HPP
#define RA2_SHARED_TUNNEL_LOCOMOTION_HPP

#include "shared/locomotion.hpp"

extern CoordStruct unknown_coord_ac0f30;            // 0x00AC0F30
extern "C" GUID const CLSID_TunnelLocomotionClass;  // 0x007A1F90

class TunnelLocomotionClass : public LocomotionClass {
public:
    TunnelLocomotionClass();                                                    // 0x006EFBE0
    TunnelLocomotionClass(NoInitClass const &noinit) :                          // inline (Load)
        LocomotionClass(noinit), unknown_34(0) {}

    virtual HRESULT __stdcall GetClassID(GUID *clsid);                          // 0x006F12B0
    virtual HRESULT __stdcall Load(IStream *stream);                            // 0x006F12F0
    virtual int Size() { return sizeof(TunnelLocomotionClass); }                // 0x006F13A0 (inline)

    virtual bool __stdcall Is_Moving();                                         // 0x006EFC30
    virtual CoordStruct __stdcall Destination();                                // 0x006EFC70
    virtual int __stdcall Can_Enter_Cell(CellStruct cell);                      // 0x006F1230
    virtual bool __stdcall Is_To_Have_Shadow();                                 // 0x006F1200
    virtual Matrix3D __stdcall Draw_Matrix(int *key);                           // 0x006F0CE0
    virtual int __stdcall Visual_Character(bool raw);                           // 0x006F0390
    virtual int __stdcall Z_Adjust();                                           // 0x006F0FF0
    virtual int __stdcall Z_Gradient();                                         // 0x006F11C0
    virtual bool __stdcall Process();                                           // 0x006F0000
    virtual void __stdcall Move_To(CoordStruct to);                             // 0x006EFCD0
    virtual void __stdcall Stop_Moving();                                       // 0x006EFDE0
    virtual void __stdcall Do_Turn(UnknownFacingDir dir);                       // 0x006F1280
    virtual int __stdcall Layer();                                              // 0x006F1340
    virtual bool __stdcall Is_Moving_Now();                                     // 0x006EFC40
    virtual int __stdcall State();                                              // 0x006F1360
    virtual bool __stdcall Is_Surfacing();                                      // 0x006F1380

    int unknown_18;                             // +0x18 state
    CoordStruct unknown_1c;                     // +0x1C
    CDTimerClass<FrameTimerClass> unknown_28;   // +0x28
    int unknown_34;                             // +0x34
    bool unknown_38;                            // +0x38
};

#endif
