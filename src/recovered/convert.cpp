// convert.cpp: the original translation unit re-filed as one source (Route A): the accepted
// bodies of its canonical compile group in address order, under the unit's own header
// state (its switches and includes in their original order). The module map
// manifests/original_target/modules/convert.json carries the addresses and the rows that
// stay in their own files.


#define CONVERT_NAMED_BLITTERS
// convert.cpp unit (0x00483590-0x004861BF; TibSun convert.cpp): the empty
// rectangle of shared/shape_file.hpp (0x00851140) is this unit's first
// header-static initializer (0x00483590); ConvertClass::Drawers follows.
#define RGB_DECLARE_TO_HSV
#define CONVERT_DECLARE_DRAWERS
#ifndef VECTOR_IMPLEMENT_ALL
#define VECTOR_IMPLEMENT_ALL
#endif
#include "shared/hsv_class.hpp"
#include "shared/shape_file.hpp"
#include "shared/vector_class.hpp"
#include "shared/convert.hpp"
#include "shared/hicolor.hpp"
#include "shared/surface.hpp"


// ConvertClass::Drawers (0x00851150): its initializer (0x004835B0) and guarded
// atexit destructor (0x004835F0) are emitted by this definition.
DynamicVectorClass<ConvertClass *> ConvertClass::Drawers;


// atexit destructor of ConvertClass::Drawers (0x004835F0): emitted by its definition.


// Builds indexed or hicolor translation tables and registers the converter.

ConvertClass::ConvertClass(PaletteClass const &artpalette, PaletteClass const &screenpalette,
                          Surface *surface, int levels, bool quick)
    : BytesPerPixel(surface->Bytes_Per_Pixel()), 
      blit_plain_xlat_008(0), blit_trans_xlat_00c(0), blit_trans_darken_010(0), blit_trans_zremap_xlat_014(0),
      blit_trans_lucent75_018(0), blit_trans_lucent50_01c(0), blit_trans_lucent25_020(0), blit_plain_xlat_zread_024(0),
      blit_trans_xlat_zread_028(0), blit_trans_darken_zread_02c(0), blit_trans_zremap_xlat_zread_030(0), blit_trans_lucent75_zread_034(0),
      blit_trans_lucent50_zread_038(0), blit_trans_lucent25_zread_03c(0), blit_trans_lucent75_zread_warp_040(0), blit_trans_lucent50_zread_warp_044(0),
      blit_trans_lucent25_zread_warp_048(0), blit_plain_xlat_zread_write_04c(0), blit_trans_xlat_zread_write_050(0), blit_trans_darken_zread_write_054(0),
      blit_trans_zremap_xlat_zread_write_058(0), blit_trans_lucent75_zread_write_05c(0), blit_trans_lucent50_zread_write_060(0), blit_trans_lucent25_zread_write_064(0),
      blit_plain_xlat_alpha_068(0), blit_trans_xlat_alpha_06c(0), blit_trans_zremap_xlat_alpha_070(0), blit_trans_lucent75_alpha_074(0),
      blit_trans_lucent50_alpha_078(0), blit_trans_lucent25_alpha_07c(0), blit_trans_xlat_write_alpha_080(0), blit_trans_xlat_mult_write_alpha_084(0),
      blit_translucent_write_alpha_088(0), blit_translucent50_nonzero_alpha_08c(0), blit_translucent50_zero_alpha_090(0), blit_plain_xlat_alpha_094(0),
      blit_trans_xlat_alpha_zread_098(0), blit_trans_zremap_xlat_alpha_zread_09c(0), blit_trans_lucent75_alpha_zread_0a0(0), blit_trans_lucent50_alpha_zread_0a4(0),
      blit_trans_lucent25_alpha_zread_0a8(0), blit_trans_lucent75_alpha_zread_warp_0ac(0), blit_trans_lucent50_alpha_zread_warp_0b0(0), blit_trans_lucent25_alpha_zread_warp_0b4(0),
      blit_plain_xlat_alpha_0b8(0), blit_trans_xlat_alpha_zread_write_0bc(0), blit_trans_zremap_xlat_alpha_zread_write_0c0(0), blit_trans_lucent75_alpha_zread_write_0c4(0),
      blit_trans_lucent50_alpha_zread_write_0c8(0), blit_trans_lucent25_alpha_zread_write_0cc(0), rleblit_trans_xlat_0d0(0), rleblit_trans_darken_0d4(0),
      rleblit_trans_zremap_xlat_0d8(0), rleblit_trans_lucent75_0dc(0), rleblit_trans_lucent50_0e0(0), rleblit_trans_lucent25_0e4(0),
      rleblit_trans_xlat_zread_0e8(0), rleblit_trans_zremap_xlat_zread_0ec(0), rleblit_trans_darken_zread_0f0(0), rleblit_trans_lucent75_zread_0f4(0),
      rleblit_trans_lucent50_zread_0f8(0), rleblit_trans_lucent25_zread_0fc(0), rleblit_trans_lucent75_zread_warp_100(0), rleblit_trans_lucent50_zread_warp_104(0),
      rleblit_trans_lucent25_zread_warp_108(0), rleblit_trans_xlat_zread_write_10c(0), rleblit_trans_zremap_xlat_zread_write_110(0), rleblit_trans_darken_zread_write_114(0),
      rleblit_trans_lucent75_zread_write_118(0), rleblit_trans_lucent50_zread_write_11c(0), rleblit_trans_lucent25_zread_write_120(0), rleblit_trans_xlat_alpha_124(0),
      rleblit_trans_zremap_xlat_alpha_128(0), rleblit_trans_lucent75_alpha_12c(0), rleblit_trans_lucent50_alpha_130(0), rleblit_trans_lucent25_alpha_134(0),
      rleblit_trans_xlat_alpha_zread_138(0), rleblit_trans_zremap_xlat_alpha_zread_13c(0), rleblit_trans_lucent75_alpha_zread_140(0), rleblit_trans_lucent50_alpha_zread_144(0),
      rleblit_trans_lucent25_alpha_zread_148(0), rleblit_trans_lucent75_alpha_zread_warp_14c(0), rleblit_trans_lucent50_alpha_zread_warp_150(0), rleblit_trans_lucent25_alpha_zread_warp_154(0),
      rleblit_trans_xlat_alpha_zread_write_158(0), rleblit_trans_zremap_xlat_alpha_zread_write_15c(0), rleblit_trans_lucent75_alpha_zread_write_160(0), rleblit_trans_lucent50_alpha_zread_write_164(0),
      rleblit_trans_lucent25_alpha_zread_write_168(0),
      unknown_shadow_count(levels), AlphaPalette(0), Table(0), Remap(0), ActiveRemap(0)
{
    if (unknown_shadow_count < 1) unknown_shadow_count = 1;
    if (BytesPerPixel == 1) {
        Remap = new unsigned char[256];
        const_cast<unsigned char *>(Remap)[0] = 0;
        for (int index = 1; index < 256; ++index) {
            HSVClass hsv = artpalette[index];
            hsv.Value /= 2;
            RGBClass color = hsv.To_RGB();
            const_cast<unsigned char *>(Remap)[index] = (unsigned char)artpalette.Closest_Color(color);
        }
        AlphaPalette = new unsigned char[256 * unknown_shadow_count];
        unsigned char *translation = (unsigned char *)AlphaPalette;
        Table = translation + 256 * ((unknown_shadow_count - 1) >> 1);
        if (unknown_shadow_count == 1) {
            *translation++ = 0;
            for (int index = 1; index < 256; ++index) {
                *translation++ = (unsigned char)screenpalette.Closest_Color(artpalette[index]);
            }
        } else {
            for (int level = 0; level <= unknown_shadow_count - 1; ++level) {
                *translation++ = 0;
                for (int index = 1; index < 256; ++index) {
                    HSVClass hsv = artpalette[index];
                    hsv.Value = (unsigned char)((level * hsv.Value * 2) / (unknown_shadow_count - 1));
                    RGBClass color = hsv.To_RGB();
                    *translation++ = (unsigned char)screenpalette.Closest_Color(color);
                }
            }
        }
    } else {
        AlphaPalette = new unsigned short[256 * unknown_shadow_count];
        unsigned short *translation = (unsigned short *)AlphaPalette;
        Table = translation + 256 * ((unknown_shadow_count - 1) >> 1);
        if (!quick) Build_Brightness_Tables(translation, unknown_shadow_count, artpalette);
        HalfMask = unknown_half_mask_852fd0;
        QuarterMask = unknown_quarter_mask_852fd2;
    }
    if (!quick) Initialize_Blitters_00483B00();
    Drawers.Add(this);
}


// Original initializer body: 0x00483B00..0x00485301; independently traced full CFG.
#include "shared/basic_depth_blitters.hpp"
#include "shared/basic_depth_warp_blitters.hpp"
#include "shared/basic_depth_write_blitters.hpp"
#include "shared/basic_lucent_blitters.hpp"
#include "shared/basic_rle_depth_blitters.hpp"
#include "shared/basic_rle_lucent_blitters.hpp"
#include "shared/basic_xlat_blitters.hpp"
#include "shared/byte_rle_blitters.hpp"
#include "shared/conditional_alpha_blitters.hpp"
#include "shared/destination_blitters.hpp"
#include "shared/translucent_write_alpha_blitter.hpp"
#include "shared/plain_xlat_alpha_blitter.hpp"
#include "shared/rle_active_alpha_depth.hpp"
#include "shared/rle_alpha_blend_depth.hpp"
#include "shared/rle_alpha_depth.hpp"
#include "shared/rle_blitter.hpp"
#include "shared/rle_byte_remaining.hpp"
#include "shared/rle_darken_depth.hpp"
#include "shared/rle_lucent_depth.hpp"
#include "shared/rle_remaining_writers.hpp"
#include "shared/rle_remap_depth.hpp"
#include "shared/trans_lucent_alpha_blitter.hpp"
#include "shared/trans_lucent_alpha_depth_blitter.hpp"
#include "shared/trans_lucent_alpha_warp_blitter.hpp"
#include "shared/trans_remap_xlat_alpha_blitter.hpp"
#include "shared/trans_remap_xlat_alpha_depth_blitter.hpp"
#include "shared/trans_xlat_alpha_blitter.hpp"
#include "shared/trans_xlat_alpha_depth_blitter.hpp"
#include "shared/trans_xlat_alpha_read_blitter.hpp"
#include "shared/xlat_alpha_blitter.hpp"
void ConvertClass::Initialize_Blitters_00483B00()
{
    if (BytesPerPixel == 1) {
        Blitters[0] = new BlitPlainXlat<unsigned char>((unsigned char const *)Table);
        Blitters[1] = new BlitTransXlat<unsigned char>((unsigned char const *)Table);
        Blitters[3] = new BlitTransZRemapXlat<unsigned char>((unsigned char const *const *)&ActiveRemap, (unsigned char const *)Table);
        Blitters[2] = new BlitTransRemapDest<unsigned char>((unsigned char const *)Remap);
        Blitters[4] = new BlitTransRemapXlat<unsigned char>((unsigned char const *)Remap, (unsigned char const *)Table);
        Blitters[5] = new BlitTransRemapXlat<unsigned char>((unsigned char const *)Remap, (unsigned char const *)Table);
        Blitters[6] = new BlitTransRemapXlat<unsigned char>((unsigned char const *)Remap, (unsigned char const *)Table);
        RLEBlitters[0] = new RLEBlitTransXlat<unsigned char>((unsigned char const *)Table);
        RLEBlitters[2] = new RLEBlitTransZRemapXlat<unsigned char>((unsigned char const *const *)&ActiveRemap, (unsigned char const *)Table);
        RLEBlitters[1] = new RLEBlitTransRemapDest<unsigned char>((unsigned char const *)Remap);
        RLEBlitters[3] = new RLEBlitTransRemapXlat<unsigned char>((unsigned char const *)Remap, (unsigned char const *)Table);
        RLEBlitters[4] = new RLEBlitTransRemapXlat<unsigned char>((unsigned char const *)Remap, (unsigned char const *)Table);
        RLEBlitters[5] = new RLEBlitTransRemapXlat<unsigned char>((unsigned char const *)Remap, (unsigned char const *)Table);
        RLEBlitters[6] = new RLEBlitTransXlatZRead<unsigned char>((unsigned char const *)Table);
        RLEBlitters[7] = new RLEBlitTransZRemapXlatZRead<unsigned char>((unsigned char const *const *)&ActiveRemap, (unsigned char const *)Table);
        RLEBlitters[8] = new RLEBlitTransRemapDestZRead<unsigned char>((unsigned char const *)Remap);
        RLEBlitters[9] = new RLEBlitTransRemapXlatZRead<unsigned char>((unsigned char const *)Remap, (unsigned char const *)Table);
        RLEBlitters[10] = new RLEBlitTransRemapXlatZRead<unsigned char>((unsigned char const *)Remap, (unsigned char const *)Table);
        RLEBlitters[11] = new RLEBlitTransRemapXlatZRead<unsigned char>((unsigned char const *)Remap, (unsigned char const *)Table);
        RLEBlitters[15] = new RLEBlitTransXlatZReadWrite<unsigned char>((unsigned char const *)Table);
        RLEBlitters[16] = new RLEBlitTransZRemapXlatZReadWrite<unsigned char>((unsigned char const *const *)&ActiveRemap, (unsigned char const *)Table);
        RLEBlitters[17] = new RLEBlitTransRemapDestZReadWrite<unsigned char>((unsigned char const *)Remap);
        RLEBlitters[18] = new RLEBlitTransRemapXlatZReadWrite<unsigned char>((unsigned char const *)Remap, (unsigned char const *)Table);
        RLEBlitters[19] = new RLEBlitTransRemapXlatZReadWrite<unsigned char>((unsigned char const *)Remap, (unsigned char const *)Table);
        RLEBlitters[20] = new RLEBlitTransRemapXlatZReadWrite<unsigned char>((unsigned char const *)Remap, (unsigned char const *)Table);
    } else {
        Blitters[0] = new BlitPlainXlat<unsigned short>((unsigned short const *)Table);
        Blitters[1] = new BlitTransXlat<unsigned short>((unsigned short const *)Table);
        Blitters[3] = new BlitTransZRemapXlat<unsigned short>((unsigned char const *const *)&ActiveRemap, (unsigned short const *)Table);
        Blitters[2] = new BlitTransDarken<unsigned short>(HalfMask);
        Blitters[4] = new BlitTransLucent75<unsigned short>((unsigned short const *)Table, QuarterMask);
        Blitters[5] = new BlitTransLucent50<unsigned short>((unsigned short const *)Table, HalfMask);
        Blitters[6] = new BlitTransLucent25<unsigned short>((unsigned short const *)Table, QuarterMask);
        Blitters[7] = new BlitPlainXlatZRead<unsigned short>((unsigned short const *)Table);
        Blitters[8] = new BlitTransXlatZRead<unsigned short>((unsigned short const *)Table);
        Blitters[10] = new BlitTransZRemapXlatZRead<unsigned short>((unsigned char const *const *)&ActiveRemap, (unsigned short const *)Table);
        Blitters[9] = new BlitTransDarkenZRead<unsigned short>(HalfMask);
        Blitters[11] = new BlitTransLucent75ZRead<unsigned short>((unsigned short const *)Table, QuarterMask);
        Blitters[12] = new BlitTransLucent50ZRead<unsigned short>((unsigned short const *)Table, HalfMask);
        Blitters[13] = new BlitTransLucent25ZRead<unsigned short>((unsigned short const *)Table, QuarterMask);
        Blitters[14] = new BlitTransLucent75ZReadWarp<unsigned short>((unsigned short const *)Table, QuarterMask);
        Blitters[15] = new BlitTransLucent50ZReadWarp<unsigned short>((unsigned short const *)Table, HalfMask);
        Blitters[16] = new BlitTransLucent25ZReadWarp<unsigned short>((unsigned short const *)Table, QuarterMask);
        Blitters[17] = new BlitPlainXlatZReadWrite<unsigned short>((unsigned short const *)Table);
        Blitters[18] = new BlitTransXlatZReadWrite<unsigned short>((unsigned short const *)Table);
        Blitters[20] = new BlitTransZRemapXlatZReadWrite<unsigned short>((unsigned char const *const *)&ActiveRemap, (unsigned short const *)Table);
        Blitters[19] = new BlitTransDarkenZReadWrite<unsigned short>(HalfMask);
        Blitters[21] = new BlitTransLucent75ZReadWrite<unsigned short>((unsigned short const *)Table, QuarterMask);
        Blitters[22] = new BlitTransLucent50ZReadWrite<unsigned short>((unsigned short const *)Table, HalfMask);
        Blitters[23] = new BlitTransLucent25ZReadWrite<unsigned short>((unsigned short const *)Table, QuarterMask);
        Blitters[24] = new BlitPlainXlatAlpha<unsigned short>((unsigned short const *)AlphaPalette, unknown_shadow_count);
        Blitters[25] = new BlitTransXlatAlpha<unsigned short>((unsigned short const *)AlphaPalette, unknown_shadow_count);
        Blitters[26] = new BlitTransZRemapXlatAlpha<unsigned short>((unsigned char const *const *)&ActiveRemap, (unsigned short const *)AlphaPalette, unknown_shadow_count);
        Blitters[27] = new BlitTransLucent75Alpha<unsigned short>((unsigned short const *)AlphaPalette, unknown_shadow_count, QuarterMask);
        Blitters[28] = new BlitTransLucent50Alpha<unsigned short>((unsigned short const *)AlphaPalette, unknown_shadow_count, HalfMask);
        Blitters[29] = new BlitTransLucent25Alpha<unsigned short>((unsigned short const *)AlphaPalette, unknown_shadow_count, QuarterMask);
        Blitters[30] = new BlitTransXlatWriteAlpha<unsigned short>();
        Blitters[31] = new BlitTransXlatMultWriteAlpha<unsigned short>();
        Blitters[32] = new BlitTranslucentWriteAlpha<unsigned short>((unsigned short const *)AlphaPalette);
        Blitters[33] = new BlitTranslucent50NonzeroAlpha<unsigned short>((unsigned short const *)Table, HalfMask);
        Blitters[34] = new BlitTranslucent50ZeroAlpha<unsigned short>((unsigned short const *)Table, HalfMask);
        Blitters[35] = new BlitPlainXlatAlpha<unsigned short>((unsigned short const *)AlphaPalette, unknown_shadow_count);
        Blitters[36] = new BlitTransXlatAlphaZRead<unsigned short>((unsigned short const *)AlphaPalette, unknown_shadow_count);
        Blitters[37] = new BlitTransZRemapXlatAlphaZRead<unsigned short>((unsigned char const *const *)&ActiveRemap, (unsigned short const *)AlphaPalette, unknown_shadow_count);
        Blitters[38] = new BlitTransLucent75AlphaZRead<unsigned short>((unsigned short const *)AlphaPalette, unknown_shadow_count, QuarterMask);
        Blitters[39] = new BlitTransLucent50AlphaZRead<unsigned short>((unsigned short const *)AlphaPalette, unknown_shadow_count, HalfMask);
        Blitters[40] = new BlitTransLucent25AlphaZRead<unsigned short>((unsigned short const *)AlphaPalette, unknown_shadow_count, QuarterMask);
        Blitters[41] = new BlitTransLucent75AlphaZReadWarp<unsigned short>((unsigned short const *)AlphaPalette, unknown_shadow_count, QuarterMask);
        Blitters[42] = new BlitTransLucent50AlphaZReadWarp<unsigned short>((unsigned short const *)AlphaPalette, unknown_shadow_count, HalfMask);
        Blitters[43] = new BlitTransLucent25AlphaZReadWarp<unsigned short>((unsigned short const *)AlphaPalette, unknown_shadow_count, QuarterMask);
        Blitters[44] = new BlitPlainXlatAlpha<unsigned short>((unsigned short const *)AlphaPalette, unknown_shadow_count);
        Blitters[45] = new BlitTransXlatAlphaZReadWrite<unsigned short>((unsigned short const *)AlphaPalette, unknown_shadow_count);
        Blitters[46] = new BlitTransZRemapXlatAlphaZReadWrite<unsigned short>((unsigned char const *const *)&ActiveRemap, (unsigned short const *)AlphaPalette, unknown_shadow_count);
        Blitters[47] = new BlitTransLucent75AlphaZReadWrite<unsigned short>((unsigned short const *)AlphaPalette, unknown_shadow_count, QuarterMask);
        Blitters[48] = new BlitTransLucent50AlphaZReadWrite<unsigned short>((unsigned short const *)AlphaPalette, unknown_shadow_count, HalfMask);
        Blitters[49] = new BlitTransLucent25AlphaZReadWrite<unsigned short>((unsigned short const *)AlphaPalette, unknown_shadow_count, QuarterMask);
        RLEBlitters[0] = new RLEBlitTransXlat<unsigned short>((unsigned short const *)Table);
        RLEBlitters[2] = new RLEBlitTransZRemapXlat<unsigned short>((unsigned char const *const *)&ActiveRemap, (unsigned short const *)Table);
        RLEBlitters[1] = new RLEBlitTransDarken<unsigned short>(HalfMask);
        RLEBlitters[3] = new RLEBlitTransLucent75<unsigned short>((unsigned short const *)Table, QuarterMask);
        RLEBlitters[4] = new RLEBlitTransLucent50<unsigned short>((unsigned short const *)Table, HalfMask);
        RLEBlitters[5] = new RLEBlitTransLucent25<unsigned short>((unsigned short const *)Table, QuarterMask);
        RLEBlitters[6] = new RLEBlitTransXlatZRead<unsigned short>((unsigned short const *)Table);
        RLEBlitters[7] = new RLEBlitTransZRemapXlatZRead<unsigned short>((unsigned char const *const *)&ActiveRemap, (unsigned short const *)Table);
        RLEBlitters[8] = new RLEBlitTransDarkenZRead<unsigned short>(HalfMask);
        RLEBlitters[9] = new RLEBlitTransLucent75ZRead<unsigned short>((unsigned short const *)Table, QuarterMask);
        RLEBlitters[10] = new RLEBlitTransLucent50ZRead<unsigned short>((unsigned short const *)Table, HalfMask);
        RLEBlitters[11] = new RLEBlitTransLucent25ZRead<unsigned short>((unsigned short const *)Table, QuarterMask);
        RLEBlitters[12] = new RLEBlitTransLucent75ZReadWarp<unsigned short>((unsigned short const *)Table, QuarterMask);
        RLEBlitters[13] = new RLEBlitTransLucent50ZReadWarp<unsigned short>((unsigned short const *)Table, HalfMask);
        RLEBlitters[14] = new RLEBlitTransLucent25ZReadWarp<unsigned short>((unsigned short const *)Table, QuarterMask);
        RLEBlitters[15] = new RLEBlitTransXlatZReadWrite<unsigned short>((unsigned short const *)Table);
        RLEBlitters[16] = new RLEBlitTransZRemapXlatZReadWrite<unsigned short>((unsigned char const *const *)&ActiveRemap, (unsigned short const *)Table);
        RLEBlitters[17] = new RLEBlitTransDarkenZReadWrite<unsigned short>(HalfMask);
        RLEBlitters[18] = new RLEBlitTransLucent75ZReadWrite<unsigned short>((unsigned short const *)Table, QuarterMask);
        RLEBlitters[19] = new RLEBlitTransLucent50ZReadWrite<unsigned short>((unsigned short const *)Table, HalfMask);
        RLEBlitters[20] = new RLEBlitTransLucent25ZReadWrite<unsigned short>((unsigned short const *)Table, QuarterMask);
        RLEBlitters[21] = new RLEBlitTransXlatAlpha<unsigned short>((unsigned short const *)AlphaPalette, unknown_shadow_count);
        RLEBlitters[22] = new RLEBlitTransZRemapXlatAlpha<unsigned short>((unsigned char const *const *)&ActiveRemap, (unsigned short const *)AlphaPalette, unknown_shadow_count);
        RLEBlitters[23] = new RLEBlitTransLucent75Alpha<unsigned short>((unsigned short const *)AlphaPalette, unknown_shadow_count, QuarterMask);
        RLEBlitters[24] = new RLEBlitTransLucent50Alpha<unsigned short>((unsigned short const *)AlphaPalette, unknown_shadow_count, HalfMask);
        RLEBlitters[25] = new RLEBlitTransLucent25Alpha<unsigned short>((unsigned short const *)AlphaPalette, unknown_shadow_count, QuarterMask);
        RLEBlitters[26] = new RLEBlitTransXlatAlphaZRead<unsigned short>((unsigned short const *)AlphaPalette, unknown_shadow_count);
        RLEBlitters[27] = new RLEBlitTransZRemapXlatAlphaZRead<unsigned short>((unsigned char const *const *)&ActiveRemap, (unsigned short const *)AlphaPalette, unknown_shadow_count);
        RLEBlitters[28] = new RLEBlitTransLucent75AlphaZRead<unsigned short>((unsigned short const *)AlphaPalette, unknown_shadow_count, QuarterMask);
        RLEBlitters[29] = new RLEBlitTransLucent50AlphaZRead<unsigned short>((unsigned short const *)AlphaPalette, unknown_shadow_count, HalfMask);
        RLEBlitters[30] = new RLEBlitTransLucent25AlphaZRead<unsigned short>((unsigned short const *)AlphaPalette, unknown_shadow_count, QuarterMask);
        RLEBlitters[31] = new RLEBlitTransLucent75AlphaZReadWarp<unsigned short>((unsigned short const *)AlphaPalette, unknown_shadow_count, QuarterMask);
        RLEBlitters[32] = new RLEBlitTransLucent50AlphaZReadWarp<unsigned short>((unsigned short const *)AlphaPalette, unknown_shadow_count, HalfMask);
        RLEBlitters[33] = new RLEBlitTransLucent25AlphaZReadWarp<unsigned short>((unsigned short const *)AlphaPalette, unknown_shadow_count, QuarterMask);
        RLEBlitters[34] = new RLEBlitTransXlatAlphaZReadWrite<unsigned short>((unsigned short const *)AlphaPalette, unknown_shadow_count);
        RLEBlitters[35] = new RLEBlitTransZRemapXlatAlphaZReadWrite<unsigned short>((unsigned char const *const *)&ActiveRemap, (unsigned short const *)AlphaPalette, unknown_shadow_count);
        RLEBlitters[36] = new RLEBlitTransLucent75AlphaZReadWrite<unsigned short>((unsigned short const *)AlphaPalette, unknown_shadow_count, QuarterMask);
        RLEBlitters[37] = new RLEBlitTransLucent50AlphaZReadWrite<unsigned short>((unsigned short const *)AlphaPalette, unknown_shadow_count, HalfMask);
        RLEBlitters[38] = new RLEBlitTransLucent25AlphaZReadWrite<unsigned short>((unsigned short const *)AlphaPalette, unknown_shadow_count, QuarterMask);
    }
}


// ConvertClass::~ConvertClass (0x00485310; TibSun convert.cpp): frees the
// blitters and tables and takes the converter off Drawers. The deleting
// destructor (vtable 0x0079DF70 slot 0, 0x00486120) expands it inline.
ConvertClass::~ConvertClass()
{
    Delete_Blitters_004853A0();

    delete [] (unsigned char *)AlphaPalette;
    AlphaPalette = 0;

    delete [] (unsigned char *)Remap;
    Remap = 0;

    Drawers.Delete(this);
}


// void ConvertClass::Delete_Blitters_004853A0() (0x004853A0)
// Deletes every blitter the converter made (Initialize_Blitters_00483B00) and clears its slot;
// the destructor 0x00485310 calls it first. Blitters 33 and 34 are released before 30-32.
#include "shared/blitter.hpp"

void ConvertClass::Delete_Blitters_004853A0()
{
    delete Blitters[0];
    Blitters[0] = 0;
    delete Blitters[1];
    Blitters[1] = 0;
    delete Blitters[2];
    Blitters[2] = 0;
    delete Blitters[3];
    Blitters[3] = 0;
    delete Blitters[4];
    Blitters[4] = 0;
    delete Blitters[5];
    Blitters[5] = 0;
    delete Blitters[6];
    Blitters[6] = 0;
    delete Blitters[7];
    Blitters[7] = 0;
    delete Blitters[8];
    Blitters[8] = 0;
    delete Blitters[9];
    Blitters[9] = 0;
    delete Blitters[10];
    Blitters[10] = 0;
    delete Blitters[11];
    Blitters[11] = 0;
    delete Blitters[12];
    Blitters[12] = 0;
    delete Blitters[13];
    Blitters[13] = 0;
    delete Blitters[14];
    Blitters[14] = 0;
    delete Blitters[15];
    Blitters[15] = 0;
    delete Blitters[16];
    Blitters[16] = 0;
    delete Blitters[17];
    Blitters[17] = 0;
    delete Blitters[18];
    Blitters[18] = 0;
    delete Blitters[19];
    Blitters[19] = 0;
    delete Blitters[20];
    Blitters[20] = 0;
    delete Blitters[21];
    Blitters[21] = 0;
    delete Blitters[22];
    Blitters[22] = 0;
    delete Blitters[23];
    Blitters[23] = 0;
    delete Blitters[24];
    Blitters[24] = 0;
    delete Blitters[25];
    Blitters[25] = 0;
    delete Blitters[26];
    Blitters[26] = 0;
    delete Blitters[27];
    Blitters[27] = 0;
    delete Blitters[28];
    Blitters[28] = 0;
    delete Blitters[29];
    Blitters[29] = 0;
    delete Blitters[33];
    Blitters[33] = 0;
    delete Blitters[34];
    Blitters[34] = 0;
    delete Blitters[30];
    Blitters[30] = 0;
    delete Blitters[31];
    Blitters[31] = 0;
    delete Blitters[32];
    Blitters[32] = 0;
    delete Blitters[35];
    Blitters[35] = 0;
    delete Blitters[36];
    Blitters[36] = 0;
    delete Blitters[37];
    Blitters[37] = 0;
    delete Blitters[38];
    Blitters[38] = 0;
    delete Blitters[39];
    Blitters[39] = 0;
    delete Blitters[40];
    Blitters[40] = 0;
    delete Blitters[41];
    Blitters[41] = 0;
    delete Blitters[42];
    Blitters[42] = 0;
    delete Blitters[43];
    Blitters[43] = 0;
    delete Blitters[44];
    Blitters[44] = 0;
    delete Blitters[45];
    Blitters[45] = 0;
    delete Blitters[46];
    Blitters[46] = 0;
    delete Blitters[47];
    Blitters[47] = 0;
    delete Blitters[48];
    Blitters[48] = 0;
    delete Blitters[49];
    Blitters[49] = 0;
    delete RLEBlitters[0];
    RLEBlitters[0] = 0;
    delete RLEBlitters[1];
    RLEBlitters[1] = 0;
    delete RLEBlitters[2];
    RLEBlitters[2] = 0;
    delete RLEBlitters[3];
    RLEBlitters[3] = 0;
    delete RLEBlitters[4];
    RLEBlitters[4] = 0;
    delete RLEBlitters[5];
    RLEBlitters[5] = 0;
    delete RLEBlitters[6];
    RLEBlitters[6] = 0;
    delete RLEBlitters[7];
    RLEBlitters[7] = 0;
    delete RLEBlitters[8];
    RLEBlitters[8] = 0;
    delete RLEBlitters[9];
    RLEBlitters[9] = 0;
    delete RLEBlitters[10];
    RLEBlitters[10] = 0;
    delete RLEBlitters[11];
    RLEBlitters[11] = 0;
    delete RLEBlitters[12];
    RLEBlitters[12] = 0;
    delete RLEBlitters[13];
    RLEBlitters[13] = 0;
    delete RLEBlitters[14];
    RLEBlitters[14] = 0;
    delete RLEBlitters[15];
    RLEBlitters[15] = 0;
    delete RLEBlitters[16];
    RLEBlitters[16] = 0;
    delete RLEBlitters[17];
    RLEBlitters[17] = 0;
    delete RLEBlitters[18];
    RLEBlitters[18] = 0;
    delete RLEBlitters[19];
    RLEBlitters[19] = 0;
    delete RLEBlitters[20];
    RLEBlitters[20] = 0;
    delete RLEBlitters[21];
    RLEBlitters[21] = 0;
    delete RLEBlitters[22];
    RLEBlitters[22] = 0;
    delete RLEBlitters[23];
    RLEBlitters[23] = 0;
    delete RLEBlitters[24];
    RLEBlitters[24] = 0;
    delete RLEBlitters[25];
    RLEBlitters[25] = 0;
    delete RLEBlitters[26];
    RLEBlitters[26] = 0;
    delete RLEBlitters[27];
    RLEBlitters[27] = 0;
    delete RLEBlitters[28];
    RLEBlitters[28] = 0;
    delete RLEBlitters[29];
    RLEBlitters[29] = 0;
    delete RLEBlitters[30];
    RLEBlitters[30] = 0;
    delete RLEBlitters[31];
    RLEBlitters[31] = 0;
    delete RLEBlitters[32];
    RLEBlitters[32] = 0;
    delete RLEBlitters[33];
    RLEBlitters[33] = 0;
    delete RLEBlitters[34];
    RLEBlitters[34] = 0;
    delete RLEBlitters[35];
    RLEBlitters[35] = 0;
    delete RLEBlitters[36];
    RLEBlitters[36] = 0;
    delete RLEBlitters[37];
    RLEBlitters[37] = 0;
    delete RLEBlitters[38];
    RLEBlitters[38] = 0;
}


// ConvertClass::Select_Blitter_00485AA0 (0x00485AA0; TibSun Blitter_From_Flags):
// the blitter for a combination of shape drawing flags (remap 0x10, darken 1,
// translucency 2/4/6, plain 0x20, z write 0x4000, z read 0x1000|0x2000,
// alpha 0x800, warp 8); the blitters are made on first use.
Blitter *ConvertClass::Select_Blitter_00485AA0(unsigned flags)
{
    static unsigned z_read_flags = 0x3000;

    if (Blitters[0] == 0) {
        Initialize_Blitters_00483B00();
    }

    if (flags & 0x10) {
        if (flags & 0x4000) {
            if (flags & 0x800) {
                return Blitters[46];
            }
            return Blitters[20];
        }
        if (flags & z_read_flags) {
            if (flags & 0x800) {
                return Blitters[37];
            }
            return Blitters[10];
        }
        if (flags & 0x800) {
            return Blitters[26];
        }
        return Blitters[3];
    }

    switch (flags & 6) {
    case 2:
        if (flags & 0x4000) {
            if (flags & 0x800) {
                return Blitters[49];
            }
            return Blitters[23];
        }
        if (flags & z_read_flags) {
            if (flags & 8) {
                if (flags & 0x800) {
                    return Blitters[43];
                }
                return Blitters[16];
            }
            if (flags & 0x800) {
                return Blitters[40];
            }
            return Blitters[13];
        }
        if (flags & 0x800) {
            return Blitters[29];
        }
        return Blitters[6];

    case 4:
        if (flags & 0x4000) {
            if (flags & 0x800) {
                return Blitters[48];
            }
            return Blitters[22];
        }
        if (flags & z_read_flags) {
            if (flags & 8) {
                if (flags & 0x800) {
                    return Blitters[42];
                }
                return Blitters[15];
            }
            if (flags & 0x800) {
                return Blitters[39];
            }
            return Blitters[12];
        }
        if (flags & 0x800) {
            return Blitters[28];
        }
        if (flags & 0x10000) {
            return Blitters[34];
        }
        if (flags & 0x20000) {
            return Blitters[33];
        }
        return Blitters[5];

    case 6:
        if (flags & 0x4000) {
            if (flags & 0x800) {
                return Blitters[47];
            }
            return Blitters[21];
        }
        if (flags & z_read_flags) {
            if (flags & 8) {
                if (flags & 0x800) {
                    return Blitters[41];
                }
                return Blitters[14];
            }
            if (flags & 0x800) {
                return Blitters[38];
            }
            return Blitters[11];
        }
        if (flags & 0x800) {
            return Blitters[27];
        }
        return Blitters[4];
    }

    if (flags & 1) {
        if (flags & 0x4000) {
            return Blitters[19];
        }
        if (flags & z_read_flags) {
            return Blitters[9];
        }
        return Blitters[2];
    }

    if (flags & 0x20) {
        if (flags & 0x4000) {
            if (flags & 0x800) {
                return Blitters[45];
            }
            return Blitters[18];
        }
        if (flags & z_read_flags) {
            if (flags & 0x800) {
                return Blitters[36];
            }
            return Blitters[8];
        }
        if (flags & 0x800) {
            return Blitters[24];
        }
        return Blitters[0];
    }

    if (flags & 0x4000) {
        if (flags & 0x800) {
            return Blitters[45];
        }
        return Blitters[18];
    }
    if (flags & z_read_flags) {
        if (flags & 0x800) {
            return Blitters[36];
        }
        return Blitters[8];
    }
    if (flags & 0x8000) {
        return Blitters[30];
    }
    if (flags & 0x100) {
        return Blitters[31];
    }
    if (flags & 0x40) {
        return Blitters[32];
    }
    if (flags & 0x800) {
        return Blitters[25];
    }
    return Blitters[1];
}


// ConvertClass::RLEBlitter_From_Flags_00485d60 (0x00485D60; TibSun
// RLEBlitter_From_Flags): the RLE blitter for a combination of shape drawing
// flags (see Select_Blitter_00485AA0); the blitters are made on first use.
RLEBlitter const *ConvertClass::RLEBlitter_From_Flags_00485d60(unsigned flags) const
{
    static unsigned z_read_flags = 0x3000;

    if (Blitters[0] == 0) {
        ((ConvertClass *)this)->Initialize_Blitters_00483B00();
    }

    if (flags & 0x10) {
        if (flags & 0x4000) {
            if (flags & 0x800) {
                return RLEBlitters[35];
            }
            return RLEBlitters[16];
        }
        if (flags & z_read_flags) {
            if (flags & 0x800) {
                return RLEBlitters[27];
            }
            return RLEBlitters[7];
        }
        if (flags & 0x800) {
            return RLEBlitters[22];
        }
        return RLEBlitters[2];
    }

    switch (flags & 6) {
    case 2:
        if (flags & 0x4000) {
            if (flags & 0x800) {
                return RLEBlitters[38];
            }
            return RLEBlitters[20];
        }
        if (flags & z_read_flags) {
            if (flags & 8) {
                if (flags & 0x800) {
                    return RLEBlitters[33];
                }
                return RLEBlitters[14];
            }
            if (flags & 0x800) {
                return RLEBlitters[30];
            }
            return RLEBlitters[11];
        }
        if (flags & 0x800) {
            return RLEBlitters[25];
        }
        return RLEBlitters[5];

    case 4:
        if (flags & 0x4000) {
            if (flags & 0x800) {
                return RLEBlitters[37];
            }
            return RLEBlitters[19];
        }
        if (flags & z_read_flags) {
            if (flags & 8) {
                if (flags & 0x800) {
                    return RLEBlitters[32];
                }
                return RLEBlitters[13];
            }
            if (flags & 0x800) {
                return RLEBlitters[29];
            }
            return RLEBlitters[10];
        }
        if (flags & 0x800) {
            return RLEBlitters[24];
        }
        return RLEBlitters[4];

    case 6:
        if (flags & 0x4000) {
            if (flags & 0x800) {
                return RLEBlitters[36];
            }
            return RLEBlitters[18];
        }
        if (flags & z_read_flags) {
            if (flags & 8) {
                if (flags & 0x800) {
                    return RLEBlitters[31];
                }
                return RLEBlitters[12];
            }
            if (flags & 0x800) {
                return RLEBlitters[28];
            }
            return RLEBlitters[9];
        }
        if (flags & 0x800) {
            return RLEBlitters[23];
        }
        return RLEBlitters[3];
    }

    if (flags & 1) {
        if (flags & 0x4000) {
            return RLEBlitters[17];
        }
        if (flags & z_read_flags) {
            return RLEBlitters[8];
        }
        return RLEBlitters[1];
    }

    if (flags & 0x20) {
        if (flags & 0x4000) {
            if (flags & 0x800) {
                return RLEBlitters[34];
            }
            return RLEBlitters[15];
        }
        if (flags & z_read_flags) {
            if (flags & 0x800) {
                return RLEBlitters[26];
            }
            return RLEBlitters[6];
        }
        if (flags & 0x800) {
            return RLEBlitters[21];
        }
        return RLEBlitters[0];
    }

    if (flags & 0x4000) {
        if (flags & 0x800) {
            return RLEBlitters[34];
        }
        return RLEBlitters[15];
    }
    if (flags & z_read_flags) {
        if (flags & 0x800) {
            return RLEBlitters[26];
        }
        return RLEBlitters[6];
    }
    if (flags & 0x800) {
        return RLEBlitters[21];
    }
    return RLEBlitters[0];
}


// Unknown_00486010 (0x00486010; TibSun ConvertClass::Reinitialize_Hicolor_Tables):
// after a display format change every 16-bit converter's colour table is
// unpacked with the old format's shifts and repacked for the new format; the
// masks and blitters are rebuilt.
void __fastcall Unknown_00486010(int red_right, int red_left, int green_right, int green_left, int blue_right, int blue_left);

void __fastcall Unknown_00486010(int red_right, int red_left, int green_right, int green_left, int blue_right, int blue_left)
{
    for (int i = 0; i < ConvertClass::Drawers.Count(); i++) {
        ConvertClass *converter = ConvertClass::Drawers[i];
        if (converter->BytesPerPixel == 2) {
            unsigned short *table = (unsigned short *)converter->AlphaPalette;
            for (int index = 0; index < 256; index++) {
                unsigned short color = table[index];

                RGBClass rgb;
                rgb.Red = (unsigned char)((color >> red_left) << red_right);
                rgb.Green = (unsigned char)((color >> green_left) << green_right);
                rgb.Blue = (unsigned char)((color >> blue_left) << blue_right);

                // Repacked green first (not shared/hicolor.hpp's Build_Hicolor_Pixel order).
                table[index] = (unsigned short)(((rgb.Green >> unknown_shift_852fcc) << unknown_shift_852fc8)
                                              | ((rgb.Red >> unknown_shift_852fbc) << unknown_shift_852fb8)
                                              | ((rgb.Blue >> unknown_shift_852fc4) << unknown_shift_852fc0));
            }

            converter->HalfMask = unknown_half_mask_852fd0;
            converter->QuarterMask = unknown_quarter_mask_852fd2;

            converter->Delete_Blitters_004853A0();
            converter->Initialize_Blitters_00483B00();
        }
    }
}


// ConvertClass scalar deleting destructor (0x00486120, vtable 0x0079DF70 slot 0):
// emitted by the virtual destructor.


#include "shared/blit.hpp"
#include "shared/rgb_class.hpp"


// Blend expanded RGB channels using the wrapping alpha buffer.
inline RGBClass Expand_Hicolor_Pixel(unsigned short pixel)
{
    return RGBClass((unsigned char)((pixel >> unknown_shift_852fb8) << unknown_shift_852fbc),
                    (unsigned char)((pixel >> unknown_shift_852fc8) << unknown_shift_852fcc),
                    (unsigned char)((pixel >> unknown_shift_852fc0) << unknown_shift_852fc4));
}
template <>
void BlitTranslucentWriteAlpha<unsigned short>::BlitForward(void *target, void const *source, int length,
                                                          int, void *, void *buffer, int, int) const
{
    unsigned short *alpha = (unsigned short *)buffer;
    if (length > 0) {
        int count = length;
        do {
            unsigned char color = *(unsigned char const *)source;
            source = (unsigned char const *)source + 1;
            if (color) {
                unsigned int weight = *alpha;
                unsigned int inverse = 255 - weight;
                if (weight == 255) weight = 256;
                RGBClass foreground = Expand_Hicolor_Pixel(Palette[color]);
                RGBClass background = Expand_Hicolor_Pixel(*(unsigned short *)target);
                int red = (int)(background.Red * inverse + foreground.Red * weight) >> 8;
                int green = (int)(background.Green * inverse + foreground.Green * weight) >> 8;
                int blue = (int)(background.Blue * inverse + foreground.Blue * weight) >> 8;
                if (blue > 255) blue = 255;
                int bounded_green = green > 255 ? 255 : green;
                *(unsigned short *)target = (unsigned short)Build_Hicolor_Pixel(red > 255 ? 255 : red, bounded_green, blue);
            }
            target = (unsigned short *)target + 1;
            ++alpha;
            alpha = AlphaBuffer->Wrap_Pointer(alpha);
        } while (--count);
    }
}


// 0048c7d0: BlitPlainXlat_unsigned_char scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048c7f0: BlitTransXlat_unsigned_char scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048c810: BlitTransZRemapXlat_unsigned_char scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048c830: BlitTransRemapDest_unsigned_char scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048c850: BlitTransRemapXlat_unsigned_char scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048c870: RLEBlitTransXlat_unsigned_char scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048c8b0: RLEBlitTransZRemapXlat_unsigned_char scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048c8d0: RLEBlitTransRemapDest_unsigned_char scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048c8f0: RLEBlitTransRemapXlat_unsigned_char scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048c910: RLEBlitTransXlatZRead_unsigned_char scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048c930: RLEBlitTransZRemapXlatZRead_unsigned_char scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048c950: RLEBlitTransRemapDestZRead_unsigned_char scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048c970: RLEBlitTransRemapXlatZRead_unsigned_char scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048c990: RLEBlitTransXlatZReadWrite_unsigned_char scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048c9b0: RLEBlitTransZRemapXlatZReadWrite_unsigned_char scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048c9d0: RLEBlitTransRemapDestZReadWrite_unsigned_char scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048c9f0: RLEBlitTransRemapXlatZReadWrite_unsigned_char scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048ca10: BlitPlainXlat_unsigned_short scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048ca30: BlitTransZRemapXlat_unsigned_short scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048ca50: BlitTransDarken_unsigned_short scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048ca70: BlitTransLucent75_unsigned_short scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048ca90: BlitTransLucent50_unsigned_short scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048cab0: BlitTransLucent25_unsigned_short scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048cad0: BlitPlainXlatZRead_unsigned_short scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048caf0: BlitTransXlatZRead_unsigned_short scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048cb10: BlitTransZRemapXlatZRead_unsigned_short scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048cb30: BlitTransDarkenZRead_unsigned_short scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048cb50: BlitTransLucent75ZRead_unsigned_short scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048cb70: BlitTransLucent50ZRead_unsigned_short scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048cb90: BlitTransLucent25ZRead_unsigned_short scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048cbb0: BlitTransLucent75ZReadWarp_unsigned_short scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048cbd0: BlitTransLucent50ZReadWarp_unsigned_short scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048cbf0: BlitTransLucent25ZReadWarp_unsigned_short scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048cc10: BlitPlainXlatZReadWrite_unsigned_short scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048cc30: BlitTransXlatZReadWrite_unsigned_short scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048cc50: BlitTransZRemapXlatZReadWrite_unsigned_short scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048cc70: BlitTransDarkenZReadWrite_unsigned_short scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048cc90: BlitTransLucent75ZReadWrite_unsigned_short scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048ccb0: BlitTransLucent50ZReadWrite_unsigned_short scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048ccd0: BlitTransLucent25ZReadWrite_unsigned_short scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048ce90: BlitTransXlatMultWriteAlpha_unsigned_short scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048ceb0: BlitTranslucentWriteAlpha_unsigned_short scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048ced0: BlitTranslucent50NonzeroAlpha_unsigned_short scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048cef0: BlitTranslucent50ZeroAlpha_unsigned_short scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048d270: RLEBlitTransZRemapXlat_unsigned_short scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048d290: RLEBlitTransDarken_unsigned_short scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048d2b0: RLEBlitTransLucent75_unsigned_short scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048d2d0: RLEBlitTransLucent50_unsigned_short scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048d2f0: RLEBlitTransLucent25_unsigned_short scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048d310: RLEBlitTransXlatZRead_unsigned_short scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048d330: RLEBlitTransZRemapXlatZRead_unsigned_short scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048d350: RLEBlitTransDarkenZRead_unsigned_short scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048d370: RLEBlitTransLucent75ZRead_unsigned_short scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048d390: RLEBlitTransLucent50ZRead_unsigned_short scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048d3b0: RLEBlitTransLucent25ZRead_unsigned_short scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048d3d0: RLEBlitTransLucent75ZReadWarp_unsigned_short scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048d3f0: RLEBlitTransLucent50ZReadWarp_unsigned_short scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048d410: RLEBlitTransLucent25ZReadWarp_unsigned_short scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048d430: RLEBlitTransXlatZReadWrite_unsigned_short scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048d450: RLEBlitTransZRemapXlatZReadWrite_unsigned_short scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048d470: RLEBlitTransDarkenZReadWrite_unsigned_short scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048d490: RLEBlitTransLucent75ZReadWrite_unsigned_short scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048d4b0: RLEBlitTransLucent50ZReadWrite_unsigned_short scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// 0048d4d0: RLEBlitTransLucent25ZReadWrite_unsigned_short scalar deleting destructor.
// Emitted naturally by its new expression in ConvertClass_Initialize_Blitters_00483b00.cpp.


// Container members this unit emits by its own use of its lists (bodies: shared/vector_class.hpp):
// DynamicVectorClass<ConvertClass *>::Clear (0x00486240; DynamicVectorClass<ConvertClass *> vtable 0x0079df30 slot 3).
// DynamicVectorClass<ConvertClass *>::ID_pointer (0x00486270; DynamicVectorClass<ConvertClass *> vtable 0x0079df30 slot 5).
// VectorClass<ConvertClass *>::Fetch (0x00486290; VectorClass<ConvertClass *> vtable 0x0079df50 slot 6).
// VectorClass<ConvertClass *>::operator equal (0x0048D970; VectorClass<ConvertClass *> vtable 0x0079df50 slot 1).
// VectorClass<ConvertClass *>::Resize (0x0048D9B0; VectorClass<ConvertClass *> vtable 0x0079df50 slot 2).
// VectorClass<ConvertClass *>::Clear (0x0048DA60; VectorClass<ConvertClass *> vtable 0x0079df50 slot 3).
// VectorClass<ConvertClass *>::ID_object (0x0048DA90; VectorClass<ConvertClass *> vtable 0x0079df50 slot 4).
// VectorClass<ConvertClass *>::ID_pointer (0x0048DAD0; VectorClass<ConvertClass *> vtable 0x0079df50 slot 5).
// DynamicVectorClass<ConvertClass *>::Resize (0x0048DAF0; DynamicVectorClass<ConvertClass *> vtable 0x0079df30 slot 2).
// DynamicVectorClass<ConvertClass *>::ID_object (0x0048DBA0; DynamicVectorClass<ConvertClass *> vtable 0x0079df30 slot 4).
