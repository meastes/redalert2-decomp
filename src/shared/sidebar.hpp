// SidebarClass: the sidebar layer of the screen chain (Sidebar.CPP, from the
// header statics at 0x0067B2C0; RTTI vtable 0x007AB408, 55 slots), derived
// from PowerClass, with its nested gadgets SBGadgetClass (vtable 0x007AB2F4)
// and StripClass::SelectClass (vtable 0x007AB37C).
//
// Evidenced: the unit's static members and their guarded initializers
// (0x0067B4B0-0x0067B6DF), the constructor 0x0067B700 (four 0xE64-byte strips
// at +0x1540, the flags at +0x4ED8..+0x4EE6). Names are TS/RA1 hypotheses
// or unknown_.
#ifndef RA2_SHARED_SIDEBAR_HPP
#define RA2_SHARED_SIDEBAR_HPP

#include "shared/stage.hpp"
#include "shared/power.hpp"

// A gadget with an id (RTTI ControlClass, vtable 0x0079DEA4, 34 slots).
class ControlClass : public GadgetClass {
public:
    ControlClass(unsigned id, int x, int y, int w, int h, unsigned flags = 0, bool sticky = false);  // 0x00483430
    virtual unsigned Get_ID() const;                    // slot 17 0x00483520
    virtual void unknown_slot27();                      // slot 27 0x00483530
    virtual void unknown_slot31();                      // slot 31 0x004834B0
    virtual void unknown_slot33();                      // slot 33 0x00483510

    unsigned ID;                                        // +0x24
    GadgetClass *Peer;                                  // +0x28
};

// Westwood's tag for the constructors that rebuild an object in place.
class InitClass {
};

// UnknownStage: shared/stage.hpp.

// One build icon entry of a strip (0x30 bytes; constructor 0x00682480,
// empty destructor kept at 0x0040D130).
struct UnknownBuildable30 {
    ~UnknownBuildable30() {}
    char unknown_00[0x14];
    UnknownStage Stage;                                 // +0x14
    int unknown_2c;                                     // +0x2C
};

class SidebarClass : public PowerClass {
public:
    // The sidebar's background gadget.
    class SBGadgetClass : public GadgetClass {
    public:
        SBGadgetClass();                                // 0x0067B6E0
        virtual void unknown_slot30();                  // slot 30 0x006816B0
    };

    // One column of build icons (0xE64 bytes).
    class StripClass {
    public:
        StripClass() {}
        StripClass(InitClass const &init);              // 0x0067E660
        void Unknown_0067E770();                        // 0x0067E770 Init_Clear of a strip

        // A build icon button (0x38 bytes).
        class SelectClass : public ControlClass {
        public:
            SelectClass() : ControlClass(0, 0, 0, 60, 48, 0x19), Strip(0), Index(0) {}
            virtual void unknown_slot28();              // slot 28 0x00681600
            virtual void unknown_slot29();              // slot 29 0x00681650
            virtual void unknown_slot31();              // slot 31 0x006809F0

            StripClass *Strip;                          // +0x2C
            int Index;                                  // +0x30
            int unknown_34;                             // +0x34
        };

        UnknownStage unknown_00;                        // +0x00
        char unknown_18[0x54 - 0x18];
        UnknownBuildable30 Buildables[75];              // +0x54
    };

    SidebarClass();                                     // 0x0067B700
    SidebarClass(NoInitClass const &noinit);            // 0x0067B7B0

    virtual void One_Time();                            // slot 5  0x0067B890
    virtual void Init_Clear();                          // slot 7  0x0067B8B0
    virtual void Init_IO();                             // slot 8  0x0067BAD0
    virtual void AI(int &input, Point2D const &xy);     // slot 10 0x0067DC90
    virtual void Draw_It(bool complete = false);        // slot 16 0x0067CF80
    virtual void unknown_slot30();                      // slot 30 0x00682290
    virtual void unknown_slot31();                      // slot 31 0x006822A0
    virtual wchar_t const *unknown_slot33(int id);      // slot 33 0x00681ED0
    virtual void unknown_slot34();                      // slot 34 0x006819A0
    virtual void unknown_slot50();                      // slot 50 0x0067BFC0
    virtual void unknown_slot53();                      // slot 53 0x0067BD90
    virtual void unknown_slot54(int unknown);           // slot 54 0x0067E210 (new; Init_Clear passes 0)

    static SBGadgetClass Background;                    // 0x00AB9718
    static ShapeButtonClass unknown_button_ab96b8;      // 0x00AB96B8
    static ShapeButtonClass unknown_button_abcc58;      // 0x00ABCC58
    static ShapeButtonClass unknown_buttons_ab9508[4];  // 0x00AB9508
    static ShapeButtonClass unknown_button_abcbe8;      // 0x00ABCBE8
    static ShapeButtonClass unknown_button_abccc0;      // 0x00ABCCC0
    static StripClass::SelectClass SelectButton[240];   // 0x00AB9740
    static void const *unknown_shape_ab9480;            // 0x00AB9480 (One_Time)

    StripClass Column[4];                               // +0x1540
    int unknown_4ed0;                                   // +0x4ED0
    int unknown_4ed4;                                   // +0x4ED4
    int unknown_4ed8;                                   // +0x4ED8
    int unknown_4edc;                                   // +0x4EDC
    bool unknown_4ee0;                                  // +0x4EE0
    bool unknown_4ee1;                                  // +0x4EE1
    bool unknown_4ee2;                                  // +0x4EE2 true after Init_Clear
    bool unknown_4ee3;                                  // +0x4EE3
    bool unknown_4ee4;                                  // +0x4EE4
    bool unknown_4ee5;                                  // +0x4EE5
    bool unknown_4ee6;                                  // +0x4EE6
};

#endif
