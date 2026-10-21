// Globals the movie unit uses that belong to other units (hypotheses).
#ifndef RA2_SHARED_MOVIE_GLOBALS_HPP
#define RA2_SHARED_MOVIE_GLOBALS_HPP

#include "shared/surface.hpp"
#include "shared/win32_window.hpp"

// Object behind the pointer at 0x00839C68; slots 3 and 4 bracket a movie
// (hide/show of something, likely the mouse).
class UnknownInterface839C68 {
public:
    virtual void Unknown_Slot0();
    virtual void Unknown_Slot1();
    virtual void Unknown_Slot2();
    virtual void Unknown_Slot3();     // +0x0C
    virtual void Unknown_Slot4();     // +0x10
};
extern UnknownInterface839C68 *unknown_object_839c68;   // 0x00839C68

// The object at 0x00A35D78; other callers pass it the theme name "INTRO".
class ThemeClass {
public:
    void Unknown_006E7E20(int theme);   // 0x006E7E20
};
extern ThemeClass Theme;                // 0x00A35D78

// Surfaces: the movie is blitted to the one at 0x00839950 at screen
// coordinates; the one at 0x00839958 is cleared first.
extern Surface *unknown_surface_839950;  // 0x00839950
extern Surface *unknown_surface_839958;  // 0x00839958
void __fastcall Unknown_004E0C90(bool unknown1, Surface *surface, int unknown2);  // 0x004E0C90

extern HWND MainWindow;               // 0x00B263D8

// The object at 0x00A40B18 rewrites a movie base name in place.
class UnknownClassA40B18 {
public:
    void Unknown_005DA3F0(char *name);   // 0x005DA3F0
};
extern UnknownClassA40B18 unknown_object_a40b18;   // 0x00A40B18

#endif
