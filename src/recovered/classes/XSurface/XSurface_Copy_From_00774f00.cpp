// bool XSurface::Copy_From(Rect const &toarea, Surface &source, Rect const &fromarea, bool trans, bool unknown) (0x00774F00, slot 2)
// Copies fromarea of source to toarea, both clipped to their surfaces: the
// seven-argument copy (slot 3) with the two surfaces' rectangles as windows.
// The seven-argument copy is defined inline here because it is expanded into
// this function; its out-of-line copy (0x00775060) is not recovered yet
// (near miss, see NOTES.md). Unresolved: the meaning of Bit_Blit's trailing
// 0, 3, 1000, 0 and of the unused last flag.
#include "shared/blitter.hpp"
#include "shared/surface.hpp"
// @ref ?Clip_Blit_Rects@@YI_NAAVRect@@ABV1@01@Z=00775190
// @ref ?Bit_Blit@@YI_NAAVSurface@@ABVRect@@01ABVBlitter@@HHHH@Z=00434ae0
// @ref ??_7?$BlitPlain@G@@6B@=007afc84
// @ref ??_7?$BlitPlain@E@@6B@=007afc94
// @ref ??_7?$BlitTrans@G@@6B@=007afca4
// @ref ??_7?$BlitTrans@E@@6B@=007afcb4

// Clips both areas (Clip_Blit_Rects) and copies with the plain or transparent
// blitter for the surface's pixel size (slot 3).
inline bool XSurface::Copy_From(Rect const &toclip, Rect const &toarea, Surface &source, Rect const &fromclip,
                                Rect const &fromarea, bool trans, bool unknown)
{
    Rect torect = toarea;
    Rect fromrect = fromarea;
    if (Clip_Blit_Rects(torect, toclip, fromrect, fromclip)) {
        if (trans) {
            if (Bytes_Per_Pixel() == 1) {
                return Bit_Blit(*this, torect, source, fromrect, BlitTrans<unsigned char>(), 0, 3, 1000, 0);
            } else {
                return Bit_Blit(*this, torect, source, fromrect, BlitTrans<unsigned short>(), 0, 3, 1000, 0);
            }
        } else {
            if (Bytes_Per_Pixel() == 1) {
                return Bit_Blit(*this, torect, source, fromrect, BlitPlain<unsigned char>(), 0, 3, 1000, 0);
            } else {
                return Bit_Blit(*this, torect, source, fromrect, BlitPlain<unsigned short>(), 0, 3, 1000, 0);
            }
        }
    }
    return false;
}

bool XSurface::Copy_From(Rect const &toarea, Surface &source, Rect const &fromarea, bool trans, bool unknown)
{
    return XSurface::Copy_From(Get_Rect(), toarea, source, source.Get_Rect(), fromarea, trans, unknown);
}
