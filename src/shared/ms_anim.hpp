// MSAnim and its shape-based animations: the main-screen animation objects
// (MSAnim.cpp by the link order, 0x005AC540-0x005AFEE0; RTTI vtables
// 0x007A6D3C MSAnim, 0x007A6D64 MSShapeAnim, 0x007A6D8C MSFadeAnim,
// 0x007A6DB4 MSOverlayAnim, 9 slots each).
//
// Evidenced: layouts from the constructors 0x005AC6A0 (MSShapeAnim),
// 0x005ACDB0 (MSFadeAnim), 0x005AD370 (MSOverlayAnim) and the destructors;
// the countdown timer idiom (Started = -1 when stopped, the remaining time
// reduced by the elapsed timeGetTime()/16 ticks) in slots 2 and 3; slot 6
// returning the current frame's screen rectangle (centred when flag 0x200
// is set). Names of slots, members and helpers are hypotheses.
#ifndef RA2_SHARED_MS_ANIM_HPP
#define RA2_SHARED_MS_ANIM_HPP

#include "shared/rect.hpp"
#include "shared/surface.hpp"
#include "shared/shape_file.hpp"
#include "shared/palette.hpp"
#include "shared/wide_string.hpp"
#include "shared/win32_api.hpp"

// timeGetTime() / 16 (0x0069A430; an identical copy follows at 0x0069A440).
class SystemTimerClass {
public:
    operator long() const;
};

// Westwood's countdown timer: Started is -1 while stopped.
template <class T>
class CDTimerClass {
public:
    CDTimerClass() : Started(Timer), DelayTime(0) {}
    CDTimerClass(long set) : Started(Timer), DelayTime(set) {}

    long Value() const
    {
        long remain = DelayTime;
        if (Started != -1) {
            long value = Timer - Started;
            if (value < remain) {
                return remain - value;
            } else {
                return 0;
            }
        }
        return remain;
    }
    void Stop()
    {
        if (Started != -1) {
            DelayTime = Value();
            Started = -1;
        }
    }
    void Start()
    {
        if (Started == -1) {
            Started = Timer;
        }
    }

    long Started;           // +0x00
    T Timer;                // +0x04
    long DelayTime;         // +0x08
};

class MSAnim {
public:
    MSAnim(int x, int y) : X(x), Y(y), unknown_0C(true) {}
    virtual ~MSAnim();                                          // slot 0 (+0x00) 0x005AC690
    virtual void Set_Unknown_0C(bool value) { unknown_0C = value; }  // slot 1 (+0x04) 0x005AFC00
    virtual void Pause() { Timer.Stop(); }                      // slot 2 (+0x08) 0x005AFC10
    virtual void Resume() { Timer.Start(); }                    // slot 3 (+0x0C) 0x005AFC60
    // MSEngine::Draw (0x005B2FB0) calls slot 4 on every animation with the
    // target surface and a rectangle to receive the area to refresh, and
    // deletes the animation when it returns true; slot 5 draws an
    // animation onto a freshly cleared surface (second argument 0).
    virtual bool Unknown_Slot4(Surface *surface, Rect *dirty) = 0;     // slot 4 (+0x10)
    virtual void Draw(Surface *surface, Rect const *clip) = 0;         // slot 5 (+0x14) clip 0: everything
    virtual Rect Get_Rect() = 0;                                // slot 6 (+0x18)
    virtual bool Unknown_Slot7() { return false; }              // slot 7 (+0x1C) 0x005AFC80 (MSEngine::Wait_For stops when true)
    virtual void Unknown_Slot8(int unknown1) {}                 // slot 8 (+0x20) 0x005AFC90

    int X;                                  // +0x04
    int Y;                                  // +0x08
    bool unknown_0C;                        // +0x0C
    CDTimerClass<SystemTimerClass> Timer;   // +0x10
};

class MSShapeAnim : public MSAnim {
public:
    MSShapeAnim(char const *filename, int x, int y, ConvertClass *drawer, int unknown_24, bool unknown_34, int flags);  // 0x005AC6A0
    virtual ~MSShapeAnim();                                     // 0x005AC720
    virtual bool Unknown_Slot4(Surface *surface, Rect *dirty);     // 0x005AC850
    virtual void Draw(Surface *surface, Rect const *clip);          // 0x005ACBB0
    virtual Rect Get_Rect();                                    // 0x005ACD00

    void Set_Frame(int frame);                                  // 0x005AC760
    void Set_Start_Frame(int frame);                            // 0x005AC810
    void Set_End_Frame(int frame);                              // 0x005AC830

    ShapeFileStruct *Shape;     // +0x1C
    ConvertClass *Drawer;       // +0x20
    int unknown_24;             // +0x24
    unsigned Frame;             // +0x28 current frame
    unsigned StartFrame;        // +0x2C
    unsigned EndFrame;          // +0x30
    bool unknown_34;            // +0x34
    int Flags;                  // +0x38 0x200: centred on X/Y
    bool OwnsShape;             // +0x3C Shape was loaded, not a cached mixfile entry
};

class MSFadeAnim : public MSShapeAnim {
public:
    MSFadeAnim(char const *filename, int x, int y, ConvertClass *drawer, int unknown_24, int flags, int unknown_44);  // 0x005ACDB0
    virtual bool Unknown_Slot4(Surface *surface, Rect *dirty);     // 0x005ACE30
    virtual void Draw(Surface *surface, Rect const *clip);          // 0x005AD210

    int unknown_40;             // +0x40
    int unknown_44;             // +0x44
};

class MSOverlayAnim : public MSFadeAnim {
public:
    MSOverlayAnim(char const *filename, int x, int y, ConvertClass *drawer, int unknown_24, int unknown_44,
                  bool unknown_48, int frame, bool unknown9);    // 0x005AD370
    virtual bool Unknown_Slot4(Surface *surface, Rect *dirty);     // 0x005AD450
    virtual void Draw(Surface *surface, Rect const *clip);          // 0x005AD6B0
    virtual bool Unknown_Slot7();                               // 0x005AD8C0
    virtual void Unknown_Slot8(int unknown1);                   // 0x005AD840

    bool unknown_48;            // +0x48
};

// The bitmap-font text printer (0x0084E9D0) and the font it draws with
// (0x0084E9E8); classes not recovered (code near 0x00431460-0x00432AC7).
// Names and parameter meanings are hypotheses from the MSBitPrintAnim calls.
class unknown_bit_font_84e9e8 {
public:
    // Stores the clip box (left, top, right, bottom) at +0x30 (0x00431460).
    void Set_Clip_431460(RECT const *box);
};
class unknown_bit_printer_84e9d0 {
public:
    // Draws text in the box x, y, width, height (0x00432490).
    void Print_432490(unknown_bit_font_84e9e8 *font, Surface *surface, unsigned short const *text, int x,
                      int y, int width, int height, int unknown8, int unknown9, int unknown10);
};
extern unknown_bit_printer_84e9d0 *unknown_bit_printer_84e9d0_ptr;   // 0x0084E9D0
extern unknown_bit_font_84e9e8 *unknown_bit_font_84e9e8_ptr;         // 0x0084E9E8

// Unicode text in a rectangle (RTTI vtable 0x007A6E2C).
class MSBitPrintAnim : public MSAnim {
public:
    MSBitPrintAnim(WideString const &text, Rect const &rect, bool unknown_31);  // 0x005AE480
    virtual ~MSBitPrintAnim();                                  // 0x005AE4F0
    virtual bool Unknown_Slot4(Surface *surface, Rect *dirty);     // 0x005AE560
    virtual void Draw(Surface *surface, Rect const *clip);          // 0x005AE620
    virtual Rect Get_Rect();                                    // 0x005AE520
    virtual bool Unknown_Slot7();                               // 0x005AE550

    void Set_Unknown_30(bool value);                            // 0x005AE510

    WideString Text;            // +0x1C
    Rect TextRect;              // +0x20
    bool unknown_30;            // +0x30 (slot 4 returns its negation)
    bool unknown_31;            // +0x31
};

// Shape or null; *allocated tells whether it was loaded into a new block
// (0x00495310, __fastcall; hypothesis).
ShapeFileStruct *__fastcall unknown_load_shape_495310(char const *filename, bool *allocated);

// Surfaces: an animation whose rectangle changes restores the old area of
// 0x00839954 from 0x00839958 (Surface::Copy_From, slot 2).
extern Surface *unknown_surface_839954;                 // 0x00839954
extern Surface *unknown_surface_839958;                 // 0x00839958

#endif
