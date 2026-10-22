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
#include "shared/string_table.hpp"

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
    // Restore-in-place form (the copy the linker kept is 0x006824F0, Sidebar.CPP).
    DisplayClass(NoInitClass const &noinit)
        : MapClass(noinit), unknown_11c8(false), unknown_11c9(false), unknown_11ca(false)
    {
    }

    virtual void One_Time();                                                    // slot 5 0x00498B70
    virtual void Init_Clear();                                                  // slot 7 0x00498BE0
    virtual void Init_IO();                                                     // slot 8 0x00498C50
    virtual void AI(int &input, Point2D const &xy);                             // slot 10 0x00499A20
    // Mode switches toggled by the sidebar buttons 0x8066 / 0x8065 (-1 toggles;
    // hypotheses: Sell_Mode_Control / Repair_Mode_Control, with +0x11AD/+0x11AC).
    void Unknown_0049C7C0(int control);                                         // 0x0049C7C0
    void Unknown_0049CA20(int control);                                         // 0x0049CA20
    // The screen's load and save (0x0049E810, 0x0049E840).
    virtual HRESULT unknown_slot30(IStream *stream);                  // slot 30
    virtual HRESULT unknown_slot31(IStream *stream);                  // slot 31
    virtual void unknown_slot32();                                    // slot 32
    // Help text of a button id (RadarClass 0x00634AA0, PowerClass 0x0061D1C0 for id 999).
    virtual wchar_t const *unknown_slot33(int id);                   // slot 33
    virtual void unknown_slot34();                                    // slot 34 0x0049E7D0 places the controls
    virtual void unknown_slot35();                                    // slot 35
    // Cell tests (0x00499BB0, 0x00499FC0; meaning not recovered).
    virtual bool unknown_slot36(CellStruct const &cell, int arg2);    // slot 36
    virtual bool unknown_slot37(CellStruct const &cell, int arg2, int arg3);  // slot 37
    virtual void unknown_slot38();                                    // slot 38
    virtual void unknown_slot39();                                    // slot 39
    virtual int unknown_slot40() = 0;                                 // slot 40 (pure; MouseClass 0x0040D150 returns its shape)
    virtual void unknown_slot41();                                    // slot 41
    // Slot 42 (0x00498C80): One_Time passes it the tactical view rectangle.
    virtual void unknown_slot42(Rect const &rect);
    virtual void unknown_slot43();                                    // slot 43 0x0040D120
    virtual void unknown_slot44(Point2D const &point);               // slot 44 0x0049AF80
    virtual void unknown_slot45();                                    // slot 45 0x0049C490
    virtual void unknown_slot46();                                    // slot 46 0x0049B0F0
    virtual void unknown_slot47();                                    // slot 47 0x0049C500
    virtual void unknown_slot48();                                    // slot 48 0x0049BB20
    virtual void unknown_slot49(int unknown);                         // slot 49 0x0049AF90

    // The tactical area's gadget (0x00852910; RTTI DisplayClass::TacticalClass).
    // Constructor: GadgetClass(0, 0, 0, 0, 0x7F, true) inlined (0x00498A00).
    class TacticalClass : public GadgetClass {
    public:
        TacticalClass() : GadgetClass(0, 0, 0, 0, 0x7F, true) {}
        virtual int Action(unsigned flags, unsigned &key);      // slot 31 0x0049AE70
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
