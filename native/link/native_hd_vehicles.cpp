// HD vehicles (native addition, not in the original; lane C16, user 2026-11-14: the
// Enhancements page's "HD vehicles", Off or 2x, off by default and in the Original preset).
// Written from the behaviour the redalert2-recomp design notes describe (docs/voxels.md: the
// sub-pixel passes of the voxel finish stage, a 2x image that follows the unit's own 1x pixels,
// shown where the picture still shows them); no code taken from it, and the mechanism here is
// our own: the game's draw path is recovered C++, so the 2x image is made by the game's own
// code run again at 2x, not learnt from the 1x picture.
//
// The game draws exactly what it drew before; the 2x image exists beside it:
//   * VoxelDrawSystem::Render 0x007178E0 draws a voxel object (or its shadow) into the
//     256x256 voxel buffer. With HD on, three more passes draw it again, each starting half
//     a pixel further left, up, or both (VoxelLibrary::Render_Object / Render_Shadow start
//     offsets, Native_Hd_Voxel_Dx/Dy); the four 1x images interleaved are the 2x image of the
//     same object (each pass is a whole 1x image, so there are no holes). The buffer and its
//     depth buffer get their 1x contents back.
//   * Every Bit_Blit 0x00434B40 whose source holds a 2x image (the voxel buffer, then the
//     unit's 256x256 staging surface, then the battlefield, then the screen) runs the same
//     blitter (the house colours, lighting, shadow darkening) over the 2x rows into the
//     destination's 2x image, for the destination pixels the 1x blit changed (the depth
//     buffer's say: a pixel the 1x blit did not write is not taken) and the transparent ones
//     beside them (the 2x edge). DirectDraw copies (DSurface::Copy_From) carry it along.
//   * Each 2x pixel group is stamped with the 1x value it belongs to; it counts only while the
//     surface still holds that value there, so whatever is drawn later over a unit (a health
//     bar, smoke, the cursor) shows at 1x, and nothing needs clearing.
//   * The host (platform/sdl/host.cpp) lays the screen's 2x pixels over the picture where they
//     still count, at the picture's scale: with Map zoom the units are genuinely sharper.
// The game's voxel and shadow caches are off while HD is on (cached images have no 2x image):
// the game's own DisableVoxelCache / DisableShadowCache behaviour. The setting is taken when a
// game starts or loads, so a cache filled with it off is never used with it on.
#include "shared/surface.hpp"
#include "shared/rect.hpp"
#include "shared/blit.hpp"
#include "shared/blitter.hpp"
#include "shared/vector3.hpp"
#include "shared/voxel_draw_system.hpp"
#include "shared/voxel_render_record.hpp"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>

bool __fastcall Bit_Blit_Core_Native(Surface &dest, Rect const &destwindow, Rect const &destarea, Surface &source,
                                     Rect const &sourcewindow, Rect const &sourcearea, Blitter const &blitter,
                                     int depth, int ramp_index, int alpha, int unknown);   // blit.cpp (native fixup)
void Native_Hd_Voxel_Replay(Vector3 const &center, UnknownVoxelRecord88 **render_data);    // voxdrsys.cpp (native fixup)
extern unsigned char unknown_buffer_ae3408[256 * 256];      // 0x00AE3408 the voxel draw buffer
extern unsigned char unknown_zbuffer_ad0a70[256 * 256];     // 0x00AD0A70 its depth buffer
extern Surface *unknown_surface_839950;                     // 0x00839950 the screen
extern int unknown_voxel_record_count_ae0cb0;               // 0x00AE0CB0 objects queued for the draw
extern int unknown_voxel_shadow_count_ae3000;               // 0x00AE3000 shadows queued for the draw

// The setting (platform/sdl/enhancements.cpp): 0 off, 2 for 2x. Weak default: off.
extern "C" __attribute__((weak)) int ra2_enh_hd_vehicles(void) { return 0; }

int Native_Hd_Voxel_Dx = 0, Native_Hd_Voxel_Dy = 0;   // the passes' start offsets (8.8 fixed point)

namespace {

// A growable buffer (the link units are built in the game's dialect, without the C++ library).
template <class T>
struct Buf {
    T *p = nullptr;
    size_t n = 0;
    void resize(size_t count)
    {
        if (count <= n) return;
        p = (T *)realloc(p, count * sizeof(T));
        n = count;
    }
    void assign(size_t count, T value)
    {
        free(p);
        p = (T *)malloc(count * sizeof(T));
        n = count;
        for (size_t i = 0; i < count; ++i) p[i] = value;
    }
    T &operator[](size_t i) { return p[i]; }
    T const &operator[](size_t i) const { return p[i]; }
    T *data() { return p; }
};

bool active = false;             // taken when a game starts or loads
const bool stats = getenv("RA2_NATIVE_HD_STATS") != nullptr;
struct Stats { long renders, blits, pixels, shown, mismatched, drops; } counts = {0, 0, 0, 0, 0, 0};
// Time spent on the 2x work (microseconds; RA2_NATIVE_HD_STATS logs it per frame).
long long busy_us = 0;
long long now_us()
{
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (long long)t.tv_sec * 1000000 + t.tv_nsec / 1000;
}
struct Timed {
    long long start = now_us();
    ~Timed() { busy_us += now_us() - start; }
};

// A surface's 2x image: hd (2w x 2h) and, per 1x pixel, the 1x value it was made for.
struct Layer {
    Surface *surface = nullptr;
    int w = 0, h = 0, bpp = 0;
    Buf<uint16_t> hd, stamp;
    Buf<uint8_t> valid;
    int x0 = 0, y0 = 0, x1 = 0, y1 = 0;      // the box holding every valid pixel (empty: x0 >= x1)
    bool empty() const { return x0 >= x1 || y0 >= y1; }
    void clear_box()
    {
        for (int y = y0; y < y1; ++y) memset(&valid[(size_t)y * w + x0], 0, x1 - x0);
        x0 = y0 = x1 = y1 = 0;
    }
    void grow(int x, int y, int xe, int ye)
    {
        if (empty()) { x0 = x; y0 = y; x1 = xe; y1 = ye; return; }
        if (x < x0) x0 = x;
        if (y < y0) y0 = y;
        if (xe > x1) x1 = xe;
        if (ye > y1) y1 = ye;
    }
};
Layer *layers[16];
int layer_count = 0;

Layer *find(Surface *s)
{
    for (int i = 0; i < layer_count; ++i)
        if (layers[i]->surface == s) return layers[i];
    return nullptr;
}
Layer *make(Surface *s)
{
    int w = s->Get_Width(), h = s->Get_Height(), bpp = s->Bytes_Per_Pixel();
    Layer *l = find(s);
    if (l && l->w == w && l->h == h && l->bpp == bpp) return l;
    if (!l) {
        if (layer_count == 16) return nullptr;
        l = new Layer;
        layers[layer_count++] = l;
    }
    l->surface = s;
    l->w = w;
    l->h = h;
    l->bpp = bpp;
    l->hd.assign((size_t)w * h * 4, 0);
    l->stamp.assign((size_t)w * h, 0);
    l->valid.assign((size_t)w * h, 0);
    l->x0 = l->y0 = l->x1 = l->y1 = 0;
    return l;
}
// A layer that may hold something for the 1x size it was made for.
Layer *live(Surface *s)
{
    Layer *l = find(s);
    if (!l || l->empty()) return nullptr;
    if (l->w != s->Get_Width() || l->h != s->Get_Height() || l->bpp != s->Bytes_Per_Pixel()) return nullptr;
    return l;
}

// A 1x surface read through its lock: base pointer, stride, pixel size.
struct Pixels {
    unsigned char *base = nullptr;
    int stride = 0, bpp = 0;
    uint16_t at(int x, int y) const
    {
        unsigned char *p = base + (size_t)y * stride + (size_t)x * bpp;
        return bpp == 1 ? *p : *(uint16_t *)p;
    }
};
bool lock(Surface &s, Pixels &p)
{
    p.base = (unsigned char *)s.Lock(Point2D(0, 0));
    if (!p.base) return false;
    p.stride = s.Stride();
    p.bpp = s.Bytes_Per_Pixel();
    return true;
}

// The 2x pixel (X, Y) of a surface: its layer's where that still counts, else its 1x pixel.
inline uint16_t hd_at(Layer const *l, Pixels const &p, int X, int Y)
{
    int x = X >> 1, y = Y >> 1;
    uint16_t v = p.at(x, y);
    if (l && x >= l->x0 && x < l->x1 && y >= l->y0 && y < l->y1) {
        size_t i = (size_t)y * l->w + x;
        if (l->valid[i] && l->stamp[i] == v) return l->hd[(size_t)Y * (l->w * 2) + X];
    }
    return v;
}

// Scratch rows for the 2x blit (2x the widest blit) and a depth/alpha row the blitter may read and
// write: the start of the game's own buffers, put back after each row.
Buf<unsigned char> src_row, dst_row;
Buf<uint16_t> keep_depth, keep_alpha;

// The row a 2x blit row reads its depth or alpha values from: the game's buffer values at the 1x
// destination pixels (x, y) .. (x + w - 1, y), each twice, written at the buffer's start (what was there
// is kept in keep and put back by row_restore). The 2x blit then sees the light (the alpha buffer) the
// 1x blit saw at each pixel.
Buf<uint16_t> row_values;
template <class Buffer>
unsigned short *row_start(Buffer *b, int x, int y, int w, Buf<uint16_t> &keep)
{
    if (!b || !b->BufferHead) return nullptr;
    int length = 2 * w;
    row_values.resize(length);
    unsigned short *v = b->Get_Buffer_Offset(Point2D(x, y - b->Area.Y));
    for (int i = 0; i < w; ++i) {
        row_values[2 * i] = row_values[2 * i + 1] = *v;
        v = b->Wrap_Pointer(v + 1);
    }
    unsigned short *p = (unsigned short *)b->BufferHead;
    keep.resize(length);
    unsigned short *q = p;
    for (int i = 0; i < length; ++i) {
        keep[i] = *q;
        *q = row_values[i];
        q = b->Wrap_Pointer(q + 1);
    }
    return p;
}
template <class Buffer>
void row_restore(Buffer *b, unsigned short *p, Buf<uint16_t> const &keep, int length)
{
    if (!p) return;
    for (int i = 0; i < length; ++i) {
        *p = keep[i];
        p = b->Wrap_Pointer(p + 1);
    }
}

// The plain copies (XSurface::Copy_From's software path): a copy carries the 2x pixels as they are.
bool is_plain(Blitter const &blitter)
{
    static BlitPlain<unsigned short> plain16;
    static BlitPlain<unsigned char> plain8;
    void *vt = *(void *const *)&blitter;
    return vt == *(void **)&plain16 || vt == *(void **)&plain8;
}

// A plain copy of (sx, sy, w, h) of source to (dx, dy) of dest, after the 1x copy: the 2x pixels that
// counted in the source count in the dest; the rest of the copied area loses its own.
void copy_layer(Surface &dest, int dx, int dy, Surface &source, int sx, int sy, int w, int h)
{
    Layer *dl = live(&dest), *sl = live(&source);
    if (!sl && !dl) return;
    Timed timed;
    if (dl) {
        // The copied area takes the source's: what the destination had there goes.
        int ax = dx > dl->x0 ? dx : dl->x0, ay = dy > dl->y0 ? dy : dl->y0;
        int bx = dx + w < dl->x1 ? dx + w : dl->x1, by = dy + h < dl->y1 ? dy + h : dl->y1;
        for (int y = ay; y < by; ++y)
            if (bx > ax) memset(&dl->valid[(size_t)y * dl->w + ax], 0, bx - ax);
        if (ax <= dl->x0 && ay <= dl->y0 && bx >= dl->x1 && by >= dl->y1) dl->x0 = dl->y0 = dl->x1 = dl->y1 = 0;
    }
    if (!sl) return;
    int ax = sx > sl->x0 ? sx : sl->x0, ay = sy > sl->y0 ? sy : sl->y0;
    int bx = sx + w < sl->x1 ? sx + w : sl->x1, by = sy + h < sl->y1 ? sy + h : sl->y1;
    if (ax >= bx || ay >= by) return;
    Pixels sp, dp;
    if (!lock(source, sp)) return;
    if (!lock(dest, dp)) {
        source.Unlock();
        return;
    }
    dl = make(&dest);
    if (!dl) {
        dest.Unlock();
        source.Unlock();
        return;
    }
    int ox = dx - sx, oy = dy - sy;
    bool any = false;
    for (int y = ay; y < by; ++y) {
        int ty = y + oy;
        if (ty < 0 || ty >= dl->h) continue;
        for (int x = ax; x < bx; ++x) {
            int tx = x + ox;
            if (tx < 0 || tx >= dl->w) continue;
            size_t si = (size_t)y * sl->w + x;
            if (!sl->valid[si] || sl->stamp[si] != sp.at(x, y)) continue;
            size_t di = (size_t)ty * dl->w + tx;
            dl->valid[di] = 1;
            dl->stamp[di] = dp.at(tx, ty);
            for (int k = 0; k < 4; ++k)
                dl->hd[(size_t)(2 * ty + (k >> 1)) * (dl->w * 2) + 2 * tx + (k & 1)] =
                    sl->hd[(size_t)(2 * y + (k >> 1)) * (sl->w * 2) + 2 * x + (k & 1)];
            any = true;
        }
    }
    if (any) dl->grow(ax + ox, ay + oy, bx + ox, by + oy);
    dest.Unlock();
    source.Unlock();
}

// A shadow's 2x image (its buffer holds 1 where the shadow falls): the four passes interleaved leave
// a checkered edge where they part; a closing (3x3 dilation, then erosion) makes it a solid edge at
// 2x. The 1x render's own pixels (each group's top left) stay as drawn.
void close_shadow(Layer *l, int x0, int y0, int x1, int y1)
{
    int W = l->w * 2, X0 = 2 * x0, Y0 = 2 * y0, X1 = 2 * x1, Y1 = 2 * y1, w = X1 - X0, h = Y1 - Y0;
    static Buf<unsigned char> mask, grown;
    mask.resize((size_t)w * h);
    grown.resize((size_t)w * h);
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x) mask[(size_t)y * w + x] = l->hd[(size_t)(Y0 + y) * W + X0 + x] != 0;
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x) {
            unsigned char any = 0;
            for (int j = y - 1; j <= y + 1 && !any; ++j)
                for (int i = x - 1; i <= x + 1; ++i)
                    if (i >= 0 && j >= 0 && i < w && j < h && mask[(size_t)j * w + i]) { any = 1; break; }
            grown[(size_t)y * w + x] = any;
        }
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x) {
            if (((X0 + x) & 1) == 0 && ((Y0 + y) & 1) == 0) continue;     // the 1x render's own pixel
            unsigned char all = 1;
            for (int j = y - 1; j <= y + 1 && all; ++j)
                for (int i = x - 1; i <= x + 1; ++i)
                    if (i < 0 || j < 0 || i >= w || j >= h || !grown[(size_t)j * w + i]) { all = 0; break; }
            if (all && !mask[(size_t)y * w + x]) l->hd[(size_t)(Y0 + y) * W + X0 + x] = 1;
        }
}

}  // namespace

// Whether the game in play draws HD vehicles (the voxel caches are off then: techno.cpp fixups).
bool Native_Hd_Vehicles_Active() { return active; }

// A game starts or loads (link/native_map_zoom.cpp, beside the map zoom): it takes the setting now.
void Native_Hd_Vehicles_Start()
{
    bool on = ra2_enh_hd_vehicles() >= 2;
    if (on != active) fprintf(stderr, "hd-vehicles: %s for this game\n", on ? "2x" : "off");
    active = on;
    for (int i = 0; i < layer_count; ++i) layers[i]->clear_box();
}

// VoxelDrawSystem::Render 0x007178E0, after its 1x draw (native fixup): the three half-pixel passes.
void Native_Hd_Voxel_Passes(Rect const &rect, Vector3 const &center, UnknownVoxelRecord88 **render_data)
{
    Surface *grid = VoxelDrawSystem::Get_Surface();
    if (!active || !grid) return;
    Timed timed;
    Layer *l = make(grid);
    if (!l || l->w != 256 || l->h != 256 || l->bpp != 1) return;
    l->clear_box();
    // The passes' area: the drawn rectangle and a margin (a pass lands up to a pixel further).
    int x0 = rect.X - 2, y0 = rect.Y - 2, x1 = rect.X + rect.Width + 3, y1 = rect.Y + rect.Height + 3;
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (x1 > 256) x1 = 256;
    if (y1 > 256) y1 = 256;
    if (x0 >= x1 || y0 >= y1) return;
    int w = x1 - x0;
    static Buf<unsigned char> keep_grid, keep_z;
    keep_grid.resize((size_t)w * (y1 - y0));
    keep_z.resize((size_t)w * (y1 - y0));
    for (int y = y0; y < y1; ++y) {
        memcpy(&keep_grid[(size_t)(y - y0) * w], &unknown_buffer_ae3408[y * 256 + x0], w);
        memcpy(&keep_z[(size_t)(y - y0) * w], &unknown_zbuffer_ad0a70[y * 256 + x0], w);
    }
    int W = l->w * 2;
    for (int y = y0; y < y1; ++y)
        for (int x = x0; x < x1; ++x) l->hd[(size_t)(2 * y) * W + 2 * x] = unknown_buffer_ae3408[y * 256 + x];
    for (int pass = 1; pass < 4; ++pass) {
        int ax = pass & 1, ay = pass >> 1;
        for (int y = y0; y < y1; ++y) {
            memset(&unknown_buffer_ae3408[y * 256 + x0], 0, w);
            memset(&unknown_zbuffer_ad0a70[y * 256 + x0], 0, w);
        }
        Native_Hd_Voxel_Dx = -128 * ax;
        Native_Hd_Voxel_Dy = -128 * ay;
        Native_Hd_Voxel_Replay(center, render_data);
        for (int y = y0; y < y1; ++y)
            for (int x = x0; x < x1; ++x)
                l->hd[(size_t)(2 * y + ay) * W + 2 * x + ax] = unknown_buffer_ae3408[y * 256 + x];
    }
    Native_Hd_Voxel_Dx = Native_Hd_Voxel_Dy = 0;
    if (unknown_voxel_record_count_ae0cb0 == 0 && unknown_voxel_shadow_count_ae3000 > 0) close_shadow(l, x0, y0, x1, y1);
    for (int y = y0; y < y1; ++y) {
        memcpy(&unknown_buffer_ae3408[y * 256 + x0], &keep_grid[(size_t)(y - y0) * w], w);
        memcpy(&unknown_zbuffer_ad0a70[y * 256 + x0], &keep_z[(size_t)(y - y0) * w], w);
        for (int x = x0; x < x1; ++x) {
            size_t i = (size_t)y * 256 + x;
            l->stamp[i] = unknown_buffer_ae3408[i];
            l->valid[i] = 1;
        }
    }
    l->x0 = x0;
    l->y0 = y0;
    l->x1 = x1;
    l->y1 = y1;
    ++counts.renders;
}

// Bit_Blit 0x00434B40 (the original renamed Bit_Blit_Core_Native by a native fixup).
bool __fastcall Bit_Blit(Surface &dest, Rect const &destwindow, Rect const &destarea, Surface &source,
                         Rect const &sourcewindow, Rect const &sourcearea, Blitter const &blitter,
                         int depth, int ramp_index, int alpha, int unknown)
{
    Layer *sl = active ? live(&source) : nullptr;
    Layer *dl0 = active ? live(&dest) : nullptr;
    if (!sl && !dl0)
        return Bit_Blit_Core_Native(dest, destwindow, destarea, source, sourcewindow, sourcearea, blitter, depth, ramp_index,
                                    alpha, unknown);
    // The areas the blit will touch (Prep_For_Blit's clipping).
    Rect d = destarea, s = sourcearea;
    bool clipped = d.Is_Valid() && destwindow.Is_Valid() && s.Is_Valid() && sourcewindow.Is_Valid()
                   && Clip_Blit_Rects(d, destwindow, s, sourcewindow);
    if (!clipped)
        return Bit_Blit_Core_Native(dest, destwindow, destarea, source, sourcewindow, sourcearea, blitter, depth, ramp_index,
                                    alpha, unknown);
    int dx = destwindow.X + d.X, dy = destwindow.Y + d.Y, sx = sourcewindow.X + s.X, sy = sourcewindow.Y + s.Y;
    int rows = s.Height < d.Height ? s.Height : d.Height, cols = s.Width;
    if (dx + cols > dest.Get_Width()) cols = dest.Get_Width() - dx;
    if (is_plain(blitter) || !sl) {
        bool ok = Bit_Blit_Core_Native(dest, destwindow, destarea, source, sourcewindow, sourcearea, blitter, depth, ramp_index,
                                       alpha, unknown);
        if (ok && is_plain(blitter)) copy_layer(dest, dx, dy, source, sx, sy, cols, rows);
        return ok;
    }
    // Only the part of the blit over the source's 2x pixels is worked at 2x.
    int ax = sx > sl->x0 ? sx : sl->x0, ay = sy > sl->y0 ? sy : sl->y0;
    int bx = sx + cols < sl->x1 ? sx + cols : sl->x1, by = sy + rows < sl->y1 ? sy + rows : sl->y1;
    if (ax >= bx || ay >= by || dest.Bytes_Per_Pixel() > 2)
        return Bit_Blit_Core_Native(dest, destwindow, destarea, source, sourcewindow, sourcearea, blitter, depth, ramp_index,
                                    alpha, unknown);
    Timed timed;
    int ox = dx - sx, oy = dy - sy;            // source to destination
    int w = bx - ax, h = by - ay;
    // The destination before the blit.
    static Buf<uint16_t> before;
    before.resize((size_t)w * h);
    Pixels dp;
    if (!lock(dest, dp))
        return Bit_Blit_Core_Native(dest, destwindow, destarea, source, sourcewindow, sourcearea, blitter, depth, ramp_index,
                                    alpha, unknown);
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x) before[(size_t)y * w + x] = dp.at(ax + ox + x, ay + oy + y);
    dest.Unlock();
    bool ok = Bit_Blit_Core_Native(dest, destwindow, destarea, source, sourcewindow, sourcearea, blitter, depth, ramp_index,
                                   alpha, unknown);
    if (!ok) return ok;
    Pixels sp;
    if (!lock(source, sp)) return ok;
    if (!lock(dest, dp)) {
        source.Unlock();
        return ok;
    }
    Layer *dl = make(&dest);
    if (!dl) {
        dest.Unlock();
        source.Unlock();
        return ok;
    }
    int dbpp = dp.bpp, sbpp = sp.bpp;
    // The 2x rows: the source's 2x pixels through the same blitter onto the destination's 2x pixels as
    // they were (its own where they counted, else its 1x pixel), every depth test passing (the 1x blit
    // has decided which pixels the unit takes).
    int W2 = 2 * w;
    src_row.resize((size_t)W2 * 2);
    dst_row.resize((size_t)W2 * 2);
    static Buf<uint16_t> out;
    out.resize((size_t)W2 * 2 * h);
    for (int Y = 0; Y < 2 * h; ++Y) {
        int sY = 2 * ay + Y, dY = 2 * (ay + oy) + Y;
        unsigned short *zrow = row_start(DepthBuffer, ax + ox, dY >> 1, w, keep_depth);
        unsigned short *arow = row_start(AlphaBuffer, ax + ox, dY >> 1, w, keep_alpha);
        for (int X = 0; X < W2; ++X) {
            uint16_t sv = hd_at(sl, sp, 2 * ax + X, sY);
            if (sbpp == 1) src_row[X] = (unsigned char)sv;
            else ((uint16_t *)src_row.data())[X] = sv;
            int yb = (dY >> 1) - (ay + oy), xb = ((2 * (ax + ox) + X) >> 1) - (ax + ox);
            uint16_t dv = before[(size_t)yb * w + xb];
            if (dl0) {
                // The destination's own 2x pixel counted only if it was for the value before this blit.
                int x1 = (2 * (ax + ox) + X) >> 1, y1 = dY >> 1;
                size_t i = (size_t)y1 * dl0->w + x1;
                bool counted = x1 >= dl0->x0 && x1 < dl0->x1 && y1 >= dl0->y0 && y1 < dl0->y1 && dl0->valid[i]
                               && dl0->stamp[i] == before[(size_t)yb * w + xb];
                dv = counted ? dl0->hd[(size_t)dY * (dl0->w * 2) + 2 * (ax + ox) + X] : before[(size_t)yb * w + xb];
            }
            if (dbpp == 1) dst_row[X] = (unsigned char)dv;
            else ((uint16_t *)dst_row.data())[X] = dv;
        }
        blitter.BlitForward(dst_row.data(), src_row.data(), W2, -1, zrow, arow, alpha, 0);
        row_restore(DepthBuffer, zrow, keep_depth, W2);
        row_restore(AlphaBuffer, arow, keep_alpha, W2);
        for (int X = 0; X < W2; ++X)
            out[(size_t)Y * W2 + X] = dbpp == 1 ? dst_row[X] : ((uint16_t *)dst_row.data())[X];
    }
    // The pixels the 1x blit changed, and transparent ones beside them, take their 2x pixels.
    bool any = false;
    int gx0 = 1 << 30, gy0 = 1 << 30, gx1 = -1, gy1 = -1;
    auto changed = [&](int x, int y) {
        if (x < 0 || y < 0 || x >= w || y >= h) return false;
        return dp.at(ax + ox + x, ay + oy + y) != before[(size_t)y * w + x];
    };
    for (int y = 0; y < h; ++y) {
        int ty = ay + oy + y;
        if (ty < 0 || ty >= dl->h) continue;
        for (int x = 0; x < w; ++x) {
            int tx = ax + ox + x;
            if (tx < 0 || tx >= dl->w) continue;
            bool take = changed(x, y);
            if (!take && sp.at(ax + x, ay + y) == 0)
                take = changed(x - 1, y) || changed(x + 1, y) || changed(x, y - 1) || changed(x, y + 1);
            if (!take) continue;
            if (stats && changed(x, y) && out[(size_t)(2 * y) * W2 + 2 * x] != dp.at(tx, ty)) {
                static int told = 0;
                if (told++ < 20)
                    fprintf(stderr, "hd-vehicles: blit %d->%d bpp, 2x %04x 1x %04x before %04x src %02x src2x %04x vt %p\n", sbpp, dbpp,
                            out[(size_t)(2 * y) * W2 + 2 * x], dp.at(tx, ty), before[(size_t)y * w + x], sp.at(ax + x, ay + y),
                            hd_at(sl, sp, 2 * (ax + x), 2 * (ay + y)), *(void *const *)&blitter);
            }
            size_t di = (size_t)ty * dl->w + tx;
            dl->valid[di] = 1;
            dl->stamp[di] = dp.at(tx, ty);
            for (int k = 0; k < 4; ++k)
                dl->hd[(size_t)(2 * ty + (k >> 1)) * (dl->w * 2) + 2 * tx + (k & 1)] =
                    out[(size_t)(2 * y + (k >> 1)) * W2 + 2 * x + (k & 1)];
            if (tx < gx0) gx0 = tx;
            if (ty < gy0) gy0 = ty;
            if (tx >= gx1) gx1 = tx + 1;
            if (ty >= gy1) gy1 = ty + 1;
            any = true;
            ++counts.pixels;
        }
    }
    if (any) dl->grow(gx0, gy0, gx1, gy1);
    ++counts.blits;
    dest.Unlock();
    source.Unlock();
    return ok;
}

// DSurface::Copy_From's DirectDraw copy (native fixup): the 2x pixels follow the 1x ones.
void Native_Hd_Copied(Surface &dest, Rect const &destrect, Surface &source, Rect const &sourcerect)
{
    if (!active) return;
    int w = destrect.Width < sourcerect.Width ? destrect.Width : sourcerect.Width;
    int h = destrect.Height < sourcerect.Height ? destrect.Height : sourcerect.Height;
    copy_layer(dest, destrect.X, destrect.Y, source, sourcerect.X, sourcerect.Y, w, h);
}

// The host's overlay (platform/sdl/host.cpp): the screen's 2x pixels that still count in the picture
// it shows (pixels: the 16-bit screen, w x h, pitch in bytes) written opaque into argb (2w x 2h,
// 0xAARRGGBB), the box in 1x pixels returned in box (x, y, w, h); 0 when there is nothing (HD off,
// or no 2x pixels on the screen). The caller clears what it wrote before.
extern "C" int ra2_hd_overlay(const void *pixels, int pitch, int w, int h, uint32_t *argb, int box[4])
{
    if (!active || !unknown_surface_839950) return 0;
    Timed timed;
    Layer *l = live(unknown_surface_839950);
    if (!l || l->w != w || l->h != h || l->bpp != 2) return 0;
    int W = 2 * w;
    long shown = 0, mismatched = 0;
    for (int y = l->y0; y < l->y1; ++y) {
        const uint16_t *row = (const uint16_t *)((const unsigned char *)pixels + (size_t)y * pitch);
        for (int x = l->x0; x < l->x1; ++x) {
            size_t i = (size_t)y * w + x;
            if (!l->valid[i] || l->stamp[i] != row[x]) continue;
            for (int k = 0; k < 4; ++k) {
                uint16_t c = l->hd[(size_t)(2 * y + (k >> 1)) * W + 2 * x + (k & 1)];
                unsigned r = (c >> 11) & 31, g = (c >> 5) & 63, b = c & 31;
                argb[(size_t)(2 * y + (k >> 1)) * W + 2 * x + (k & 1)] =
                    0xFF000000u | ((r << 3 | r >> 2) << 16) | ((g << 2 | g >> 4) << 8) | (b << 3 | b >> 2);
            }
            // The 2x group's top-left pixel is the 1x render's own (pass 0): it must be the 1x pixel.
            if (l->hd[(size_t)(2 * y) * W + 2 * x] != row[x]) ++mismatched;
            ++shown;
        }
    }
    // A flicker: a picture showing fewer than half the 2x unit pixels of the one before (from at
    // least 2,000), the units falling back to 1x for a picture.
    if (counts.shown >= 2000 && shown < counts.shown / 2) ++counts.drops;
    counts.shown = shown;
    counts.mismatched = mismatched;
    static int calls = 0;
    static long long busy_before = 0;
    if (stats && ++calls % 100 == 0) {
        fprintf(stderr, "hd-vehicles: renders %ld blits %ld pixels %ld; shown %ld, mismatched %ld; 2x work %.2f ms a picture; "
                "drops %ld\n", counts.renders, counts.blits, counts.pixels, shown, mismatched, (busy_us - busy_before) / 100000.0,
                counts.drops);
        busy_before = busy_us;
    }
    box[0] = l->x0;
    box[1] = l->y0;
    box[2] = l->x1 - l->x0;
    box[3] = l->y1 - l->y0;
    return shown > 0;
}

// The counts (tests: RA2_NATIVE_HD_STATS=1 logs them each 100 frames, harness_input notes them).
extern "C" void ra2_hd_counts(long *renders, long *blits, long *pixels, long *shown, long *mismatched)
{
    *renders = counts.renders;
    *blits = counts.blits;
    *pixels = counts.pixels;
    *shown = counts.shown;
    *mismatched = counts.mismatched;
}
