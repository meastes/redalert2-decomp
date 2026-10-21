// RGBClass, PaletteClass, ConvertClass and the shape drawer: the colour and
// shape-drawing interfaces the main-screen code calls.
//
// Evidence (MSFont::Load 0x005B3FD0): a 256-entry palette of 3-byte colours
// indexed modulo 256 (signed `% 256` expansion) and assigned as a word+byte
// copy; `new` of 0x188 bytes constructed by 0x00483650 with (palette,
// palette, surface, 1, 0) and destroyed through vtable slot 0; the drawer
// 0x0049EEA0 is __fastcall (surface in ECX, drawer in EDX, 13 stack
// arguments). Names follow Westwood's palette classes; the ConvertClass
// constructor parameters and every drawer argument after `window` are
// hypotheses (`flags` 0x400 and `brightness` 1000 are the values passed).
#ifndef RA2_SHARED_PALETTE_HPP
#define RA2_SHARED_PALETTE_HPP

#include "shared/rect.hpp"
#include "shared/shape_file.hpp"

class Surface;

class RGBClass {
public:
    RGBClass() {}
    RGBClass(unsigned char red, unsigned char green, unsigned char blue) : Red(red), Green(green), Blue(blue) {}

    unsigned char Red;      // +0x00
    unsigned char Green;    // +0x01
    unsigned char Blue;     // +0x02
};

class PaletteClass {
public:
    RGBClass &operator[](int index) { return Palette[index % 256]; }
    RGBClass const &operator[](int index) const { return Palette[index % 256]; }

    // Makes this the current palette (0x00496120; a copy into 0x00851CC8
    // when it is not that palette already; name is a hypothesis).
    void Set();

    RGBClass Palette[256];  // +0x000
};

class ConvertClass {
public:
    ConvertClass(PaletteClass const &artpalette, PaletteClass const &screenpalette, Surface *surface,
                 int unknown_shadow_count, bool unknown5);           // 0x00483650
    virtual ~ConvertClass();                                         // slot 0

    char unknown_04[0x184]; // +0x004 (0x188 bytes in all, from operator new)
};

// The last argument is an 8-byte value pushed from two zeroed registers by
// every caller seen (MSFont 0x005B43D0/0x005B44F0, MSShapeAnim 0x005ACBB0):
// a Point2D passed by value (hypothesis).
void __fastcall CC_Draw_Shape(Surface *surface, ConvertClass *drawer, ShapeFileStruct const *shape, int frame,
                              Point2D const &point, Rect const &window, int flags, int unknown8,
                              int unknown9, int unknown10, int brightness, int unknown12,
                              int unknown13, Point2D offset);                  // 0x0049EEA0

// Reads a whole file into a new heap block (released with operator delete).
// Hypothesis: Westwood's Load_Alloc_Data; the file arrives in ECX.
void *__fastcall Load_Alloc_Data(class FileClass &file);            // 0x00495230

#endif
