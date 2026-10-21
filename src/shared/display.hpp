// DisplayClass: the tactical display layer of the screen chain (Display.CPP,
// from the header statics at 0x00498760; RTTI vtable 0x0079E91C, 50 slots),
// derived from MapClass.
//
// Layout from the constructor 0x00498A50 (members +0x1170..+0x11DF after
// MapClass, all cleared or set to the 0x00852610 cell) and Init_Clear
// 0x00498BE0. Unit statics: the five LayerClass objects at 0x00852578
// (initializer 0x00498950) and the TacticalClass button at 0x00852910
// (initializer 0x00498A00). Member names are unknown_ unless evidenced.
#ifndef RA2_SHARED_DISPLAY_HPP
#define RA2_SHARED_DISPLAY_HPP

#include "shared/map.hpp"

class ObjectClass;

// A display layer: a list of objects (RTTI vtable 0x0079E868, 10 slots).
class LayerClass : public DynamicVectorClass<ObjectClass *> {
public:
    virtual void unknown_slot7();
    virtual void unknown_slot8();
    virtual void unknown_slot9();
};

// The cell value DisplayClass starts its cursor cells with (0x00852610).
extern CellStruct unknown_cell_852610;

class DisplayClass : public MapClass {
public:
    DisplayClass();                                                             // 0x00498A50

    virtual void One_Time();                                                    // slot 5 0x00498B70
    virtual void Init_Clear();                                                  // slot 7 0x00498BE0
    virtual void Init_IO();                                                     // slot 8 0x00498C50
    virtual void unknown_slot30();                                    // slot 30
    virtual void unknown_slot31();                                    // slot 31
    virtual void unknown_slot32();                                    // slot 32
    virtual void unknown_slot33();                                    // slot 33
    virtual void unknown_slot34();                                    // slot 34
    virtual void unknown_slot35();                                    // slot 35
    virtual void unknown_slot36();                                    // slot 36
    virtual void unknown_slot37();                                    // slot 37
    virtual void unknown_slot38();                                    // slot 38
    virtual void unknown_slot39();                                    // slot 39
    virtual void unknown_slot40() = 0;                                // slot 40 (pure: _purecall in the vtable)
    virtual void unknown_slot41();                                    // slot 41
    // Slot 42 (0x00498C80): One_Time passes it the tactical view rectangle.
    virtual void unknown_slot42(Rect const &rect);

    // The tactical area's gadget (0x00852910; RTTI DisplayClass::TacticalClass).
    class TacticalClass : public GadgetClass {
    };
    static TacticalClass TacButton;

    static LayerClass Layer[5];                     // 0x00852578
    static void const *TransIconset;                // 0x00852614 "PLACE.SHP" (name from TS/RA1, hypothesis)
    static void const *ShadowShapes;                // 0x00852934 "SHADOW.SHP"
    static int unknown_852630;                      // 0x00852630

    CellStruct unknown_1170;        // +0x1170
    CellStruct unknown_1174;        // +0x1174
    int unknown_1178;               // +0x1178
    bool unknown_117c;              // +0x117C
    bool unknown_117d;              // +0x117D
    CellStruct unknown_117e;        // +0x117E
    CellStruct unknown_1182;        // +0x1182
    int unknown_1188;               // +0x1188
    int unknown_118c;               // +0x118C
    int unknown_1190;               // +0x1190
    int unknown_1194;               // +0x1194 -1
    bool unknown_1198;              // +0x1198
    int unknown_119c;               // +0x119C
    int unknown_11a0;               // +0x11A0
    int unknown_11a4;               // +0x11A4
    int unknown_11a8;               // +0x11A8 -1
    bool unknown_11ac;              // +0x11AC
    bool unknown_11ad;              // +0x11AD
    bool unknown_11ae;              // +0x11AE
    bool unknown_11af;              // +0x11AF
    bool unknown_11b0;              // +0x11B0
    int unknown_11b4;               // +0x11B4 -1
    int unknown_11b8;               // +0x11B8
    int unknown_11bc;               // +0x11BC
    int unknown_11c0;               // +0x11C0
    int unknown_11c4;               // +0x11C4
    bool unknown_11c8;              // +0x11C8
    bool unknown_11c9;              // +0x11C9
    bool unknown_11ca;              // +0x11CA
    bool unknown_11cb;              // +0x11CB
    bool unknown_11cc;              // +0x11CC
    bool unknown_11cd;              // +0x11CD
    int unknown_11d0;               // +0x11D0
    int unknown_11d4;               // +0x11D4
    int unknown_11d8;               // +0x11D8
    int unknown_11dc;               // +0x11DC
};

// The tactical view rectangle (0x006F1F30, returned through ECX).
Rect __fastcall Unknown_006F1F30();

#endif
