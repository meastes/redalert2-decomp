// TabClass: the command-bar layer of the screen chain (Tab.cpp, from the
// header statics at 0x006A0270; RTTI vtable 0x007A64E4, 55 slots), derived
// from SidebarClass (MouseClass < ScrollClass < TabClass < SidebarClass).
//
// Most of Tab.cpp's state is static: 25 shape buttons with their shapes,
// load flags and a slot-to-button map, two more shape buttons, the bar's
// metrics and the command names. Static functions are named by address
// (owners and meanings are hypotheses noted per declaration).
#ifndef RA2_SHARED_TAB_HPP
#define RA2_SHARED_TAB_HPP
#ifdef RA2_SHARED_MAP_VIEW_HPP
#error "shared/map_view.hpp declares light screen layers: include the full layer headers before it"
#endif

#include "shared/sidebar.hpp"

// The notice interface TabClass implements at +0x4EE8 (vtable 0x0079AE44
// for the interface itself).
#include "shared/notice.hpp"

// A 16-byte member at TabClass +0x4EEC (constructor 0x00494510 clears it).
struct UnknownTab4EEC {
    UnknownTab4EEC();
    UnknownTab4EEC(NoInitClass const &noinit) {}
    int unknown_00;
    int unknown_04;     // +0x04 (TabClass +0x4EF0, cleared by slot 53)
    bool unknown_08;
    bool unknown_09;
    bool unknown_0a;
    int unknown_0c;
};

class TabClass : public SidebarClass, public INoticeSink {
public:
    TabClass();                                                 // 0x006A06E0
    // Restore-in-place form (the copy the linker kept is 0x0059FF60, Mouse.cpp).
    TabClass(NoInitClass const &noinit)
        : SidebarClass(noinit), unknown_4eec(noinit), unknown_4efc(noinit), unknown_4f08(noinit)
    {
    }
    virtual bool INoticeSink_Unknown(int code, int arg);        // 0x006A2020 (secondary vtable 0x007A64DC)
    virtual void One_Time();                                    // slot 5  0x006A0B20
    virtual void Init_IO();                                     // slot 8  0x006A0C50
    virtual void AI(int &input, Point2D const &xy);             // slot 10 0x006A0F30
    virtual void Draw_It(bool complete = false);                // slot 16 0x006A12D0
    virtual wchar_t const *unknown_slot33(int id);              // slot 33 0x006A20B0
    virtual void unknown_slot50();                              // slot 50 0x006A0B30 (frees shapes)
    virtual void unknown_slot53();                              // slot 53 0x006A0B70 (loads shapes)
    virtual bool unknown_slot54(int unknown);                   // slot 54 0x006A0DA0

    // Frees button shape index when it was loaded (0x006A0540, __fastcall).
    static void __fastcall Unknown_006A0540(int index);
    // Index of a command name in CommandNames, else NoCommand (0x006A0580).
    static int __fastcall Unknown_006A0580(char const *name);
    // The slot-to-button map (0x006A05E0 set, 0x006A05F0 get).
    static void __fastcall Unknown_006A05E0(int slot, int button);
    static int __fastcall Unknown_006A05F0(int slot);
    // The button shown in slot, or null (0x006A0600).
    static ShapeButtonClass *__fastcall Unknown_006A0600(int slot);
    // Screen rectangle of slot (0x006A0620).
    static Rect __fastcall Unknown_006A0620(int slot);
    // Sets the bar's row count and its top edge (0x006A0670).
    static void __fastcall Unknown_006A0670(int rows);
    // Whether value lies in [unknown_int_abe370, unknown_int_abe468] (0x006A06B0).
    static int __fastcall Unknown_006A06B0(int value);
    // value relative to unknown_int_abe370, from 1 (0x006A06D0).
    static int __fastcall Unknown_006A06D0(int value);

    // Adds (0x006A0D50) or removes (0x006A0D80) the 25 buttons.
    void Unknown_006A0D50();
    void Unknown_006A0D80();

    static ShapeButtonClass Buttons[25];                // 0x00ABD918
    static ShapeButtonClass unknown_button_abe400;      // 0x00ABE400
    static ShapeButtonClass unknown_button_abe390;      // 0x00ABE390
    static void const *ButtonShapes[25];                // 0x00ABD8A0
    static bool ButtonShapeAllocated[25];               // 0x00ABE32C
    static int SlotButton[25];                          // 0x00ABE2C8

    // +0x4EE8 INoticeSink vptr
    UnknownTab4EEC unknown_4eec;                        // +0x4EEC
    CDTimerClass<FrameTimerClass> unknown_4efc;         // +0x4EFC
    CDTimerClass<FrameTimerClass> unknown_4f08;         // +0x4F08
    bool unknown_4f14;                                  // +0x4F14
    bool unknown_4f15;                                  // +0x4F15
    bool unknown_4f16;                                  // +0x4F16
};

// Command names the buttons map to (0x007F67F8, 11 entries: "Team01" ..
// "Cheer") and the value returned for an unknown name (0x007F67F4, -1).
extern int unknown_no_command_7f67f4;
extern char const *unknown_command_names_7f67f8[11];

// Tab.cpp metrics.
extern int unknown_int_abe2ac;      // 0x00ABE2AC rows
extern int unknown_int_abe370;      // 0x00ABE370
extern int unknown_int_abe374;      // 0x00ABE374 slot top
extern int unknown_int_abe37c;      // 0x00ABE37C bar top
extern int unknown_int_abe388;      // 0x00ABE388 slot pitch
extern int unknown_int_abe468;      // 0x00ABE468
// Screen layout rectangles (0x00AC1204, 0x00AC120C, 0x00AC1210).
extern Rect const *unknown_rect_ac1204;
extern Rect const *unknown_rect_ac120c;
extern Rect const *unknown_rect_ac1210;

#endif
