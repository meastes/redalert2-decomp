// Surface-to-surface and surface/buffer copies (Westwood's blit.cpp,
// 0x00434940-0x00435560).
//
// All are __fastcall free functions: the destination surface in ECX and
// the next reference in EDX. The window-taking Bit_Blit/RLE_Blit
// (0x00434B40, 0x004350C0) clip and do the work; the shorter overloads
// supply the surfaces' own rectangles as windows.
#ifndef RA2_SHARED_BLIT_HPP
#define RA2_SHARED_BLIT_HPP

#include "shared/blitter.hpp"
#include "shared/surface.hpp"

class RLEBlitter;

// An 8-byte value with a constructor that the RLE core takes by value
// (the wrapper builds it from two zeroed registers). Probably a point
// offset; name and meaning unresolved.
struct BlitPair {
    BlitPair(int x, int y) : X(x), Y(y) {}
    int X;      // +0x00
    int Y;      // +0x04
};

// Bytes needed to hold a width x height block of the surface's pixels.
int __fastcall Buffer_Size(Surface &surface, int width, int height);
// Copies rect of surface into buffer / rect of surface from buffer, through
// a temporary BSurface over the buffer memory; false for an empty rect.
bool __fastcall To_Buffer(Surface &surface, Rect const &rect, Buffer &buffer);
bool __fastcall From_Buffer(Surface &surface, Rect const &rect, Buffer &buffer);

// The core blit (0x00434B40): dest/source windows plus areas inside them.
bool __fastcall Bit_Blit(Surface &dest, Rect const &destwindow, Rect const &destrect, Surface &source,
                         Rect const &sourcewindow, Rect const &sourcerect, Blitter const &blitter,
                         int unknown1, int unknown2, int unknown3, int unknown4);

// RLE-compressed source variant (0x00435060 wrapper, 0x004350C0 core). The
// wrapper passes 0 and BlitPair(0, 0) for the two trailing core arguments.
bool __fastcall RLE_Blit(Surface &dest, Rect const &destrect, Surface &source, Rect const &sourcerect,
                         RLEBlitter const &blitter, int unknown1, int unknown2, int unknown3, int unknown4);
bool __fastcall RLE_Blit(Surface &dest, Rect const &destwindow, Rect const &destrect, Surface &source,
                         Rect const &sourcewindow, Rect const &sourcerect, RLEBlitter const &blitter,
                         int unknown1, int unknown2, int unknown3, int unknown4,
                         int unknown5, BlitPair unknown6);

#endif
