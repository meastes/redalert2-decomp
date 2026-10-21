// void MSShapeAnim::Set_Frame(int frame) (0x005AC760)
// Changes the frame, reports the old rectangle as dirty when the new one
// differs, and clamps to the last frame.
#include "shared/ms_anim.hpp"
// @ref ?unknown_dirty_839954@@3PAVUnknownDirtyList839954@@A=00839954
// @ref ?unknown_surface_839958@@3PAVSurface@@A=00839958

void MSShapeAnim::Set_Frame(int frame)
{
    Rect old = Get_Rect();
    Frame = frame;
    if (old != Get_Rect()) {
        unknown_dirty_839954->Add(old, unknown_surface_839958, old, 0, 1);
    }
    if (Frame >= (unsigned)Shape->FrameCount) {
        Frame = Shape->FrameCount - 1;
    }
}
