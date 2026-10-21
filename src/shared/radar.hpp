// RadarClass: the radar layer of the screen chain (Radar.CPP, from the header
// statics at 0x0062EB00; RTTI vtable 0x007A871C, 54 slots), derived from
// DisplayClass.
//
// Stand-in for now: its own members (+0x11E0..+0x1507, constructor
// 0x0062EDE0) are not recovered; the size is fixed by PowerClass's first
// member at +0x1508. Slots 50..53 are RadarClass's own. Needs the
// display.hpp of build/class-work/Screen/next (slot 33 signature, slots
// 43..49).
#ifndef RA2_SHARED_RADAR_HPP
#define RA2_SHARED_RADAR_HPP

#include "shared/display.hpp"
#include "shared/system_timer.hpp"
#include "shared/string_table.hpp"

// The radar's own gadget (RTTI RadarClass::RTacticalClass, vtable
// 0x007A8694; GadgetClass constructor 0x004CEFE0 inlined with flags 0x9F).
class RTacticalClass : public GadgetClass {
public:
    RTacticalClass() : GadgetClass(0, 0, 0, 0, 0x9F, true) {}
};

// Shape button (RTTI ShapeButtonClass, vtable 0x007A06A0): stand-in with
// its default constructor 0x00675020 and destructor 0x006750F0.
class ShapeButtonClass : public GadgetClass {
public:
    ShapeButtonClass();
    virtual ~ShapeButtonClass();
    char unknown_24[0x60 - 0x24];
};

// A 16-byte list header at RadarClass +0x14BC: the constructor body calls
// 0x00405BF0 (clears it, +0x0C = 0x00830FAC), the destructor 0x00405C10.
struct UnknownList14BC {
    void Unknown_00405BF0();
    void Unknown_00405C10();
    int unknown_00;
    int unknown_04;
    int unknown_08;
    void *unknown_0c;
};

// Index of a voice (EVA) entry by name (0x00716640, __fastcall; One_Time
// passes "EVA_IncomingTransmission").
int __fastcall Unknown_00716640(char const *name);

class RadarClass : public DisplayClass {
public:
    RadarClass();                                       // 0x0062EDE0
    // Restore-in-place form: the display restored, the radar's lists rebuilt
    // empty (inlined into SidebarClass(NoInitClass const &) 0x0067B7B0).
    RadarClass(NoInitClass const &noinit) : DisplayClass(noinit), unknown_14fc(0)
    {
        unknown_14bc.Unknown_00405BF0();
    }
    virtual ~RadarClass();                              // 0x0062F080 (??_G 0x00634AD0)

    virtual void One_Time();                            // slot 5  0x0062F170
    virtual void Init_Clear();                          // slot 7  0x0062F260
    virtual void Init_IO();                             // slot 8  0x0062F490
    virtual void AI(int &input, Point2D const &xy);     // slot 10 0x0062FCC0
    virtual void Draw_It(bool complete = false);        // slot 16 0x0062F580
    // Slot 33 returns the help text of a button id (PowerClass answers 999).
    virtual wchar_t const *unknown_slot33(int id);      // slot 33 0x00634AA0
    virtual void unknown_slot34();                      // slot 34 0x006306D0
    virtual void unknown_slot28();                      // slot 28 0x00630300 (MapClass's slot)
    virtual void unknown_slot29();                      // slot 29 0x00630840 (MapClass's slot)
    virtual void unknown_slot30();                      // slot 30 0x00632BF0
    virtual void unknown_slot31();                      // slot 31 0x00632E10
    virtual void unknown_slot36();                      // slot 36 0x0062FC80
    virtual void unknown_slot37();                      // slot 37 0x0062FCA0

    virtual void unknown_slot50();                      // slot 50 0x0062F210 (frees shapes)
    virtual void unknown_slot51();                      // slot 51 0x0062FBD0
    virtual void unknown_slot52();                      // slot 52 0x00630320
    virtual void unknown_slot53();                      // slot 53 0x0062F310 (loads shapes)

    // Adds (true) or removes the two radar shape buttons (0x0062F2D0).
    void Unknown_0062F2D0(bool add);
    // Sets +0x14A8 to 4 and +0x14F8 to 25 (0x0062F150; no direct callers).
    void Unknown_0062F150();

    // Statics of Radar.CPP (guarded atexit destructors: static members).
    static RTacticalClass RadarButton;                  // 0x00AB6478
    static ShapeButtonClass unknown_button_ab63e8;      // 0x00AB63E8
    static ShapeButtonClass unknown_button_ab6380;      // 0x00AB6380
    static void const *unknown_shape_ab6350;            // 0x00AB6350 freed by slot 50 when
    static bool unknown_shape_ab6350_allocated;         // 0x00AB6369 allocated
    static void const *unknown_shape_ab6318;            // 0x00AB6318
    static bool unknown_shape_ab6318_allocated;         // 0x00AB6368
    static Rect unknown_rect_ab6320;                    // 0x00AB6320 copied into three rectangles

    int unknown_11e0;                                   // +0x11E0 (One_Time: 0)
    int unknown_11e4;                                   // +0x11E4 (One_Time: 16)
    int unknown_11e8;                                   // +0x11E8 (One_Time: 48)
    int unknown_11ec;                                   // +0x11EC
    int unknown_11f0;                                   // +0x11F0 (One_Time: 49; radar button Y)
    int unknown_11f4;                                   // +0x11F4 (One_Time: 140)
    int unknown_11f8;                                   // +0x11F8 (One_Time: 108)
    int unknown_11fc;                                   // +0x11FC (One_Time: 140; radar button width)
    int unknown_1200;                                   // +0x1200 (One_Time: 108; radar button height)
    int unknown_1204;                                   // +0x1204
    Rect unknown_1208;                                  // +0x1208
    int unknown_1218;                                   // +0x1218
    int unknown_121c;                                   // +0x121C
    DynamicVectorClass<CellStruct> unknown_1220;        // +0x1220
    int unknown_1238[7];                                // +0x1238
    void *unknown_1254;                                 // +0x1254 hash table (RadarTrackingStruct -> TechnoClass *)
    DynamicVectorClass<Point2D> unknown_1258;           // +0x1258 (growth step 500)
    int unknown_1270;                                   // +0x1270
    DynamicVectorClass<Point2D> unknown_1274[22];       // +0x1274
    int unknown_1484;                                   // +0x1484
    int unknown_1488;                                   // +0x1488 1
    int unknown_148c;                                   // +0x148C
    int unknown_1490;                                   // +0x1490
    int unknown_1494;                                   // +0x1494
    Rect unknown_1498;                                  // +0x1498
    int unknown_14a8;                                   // +0x14A8
    int unknown_14ac;                                   // +0x14AC
    int unknown_14b0;                                   // +0x14B0
    int unknown_14b4;                                   // +0x14B4
    bool unknown_14b8;                                  // +0x14B8
    bool unknown_14b9;                                  // +0x14B9
    UnknownList14BC unknown_14bc;                       // +0x14BC
    int unknown_14cc;                                   // +0x14CC
    int unknown_14d0;                                   // +0x14D0 -1; One_Time stores 0x00716640's result
    bool unknown_14d4;                                  // +0x14D4
    bool unknown_14d5;                                  // +0x14D5
    bool unknown_14d6;                                  // +0x14D6
    Rect unknown_14d8;                                  // +0x14D8
    int unknown_14e8[4];                                // +0x14E8
    int unknown_14f8;                                   // +0x14F8
    CDTimerClass<SystemTimerClass> unknown_14fc;        // +0x14FC
};

#endif
