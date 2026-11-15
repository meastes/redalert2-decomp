// Test scaffolding (lane C17; NOT game behaviour): RA2_NATIVE_FONT_SELFTEST=1 makes main run
// this before WinMain and exit with its result (ctest native-font-selftest, also under Wine).
//
// BitFontClass::Draw_Char 0x004318E0 with a character that starts left of the surface on
// its top row (codex4 R740/R749/R751: SAVE0029's team-number label at the top left). The row
// pointer Buffer + (Pitch * y + x) has an unsigned Pitch: VC6's 32-bit pointers wrap the
// negative offset back into the surface, LP64/LLP64 zero-extended it to about 8 GB past it
// (port/fixups.json computes it signed). A synthetic 8x4 glyph, every bit set, is drawn at
// -4,0 and at 4,-2 on an 8x4 memory surface; the expected pixels are checked.
#include "shared/text_print.hpp"
#include "shared/surface.hpp"

extern "C" int printf(char const *format, ...);

extern "C" int ra2_native_font_selftest(void)
{
    static unsigned short map[0x10000];
    static unsigned char glyph[1 + 4];
    for (int i = 0; i < (int)sizeof glyph; ++i) glyph[i] = 0xFF;
    glyph[0] = 8;                                    // the width byte, then one byte per row
    map['A'] = 1;
    static FontDataType data;
    data.Width = 1;
    data.unknown_08 = 4;
    data.GlyphCount = 1;
    data.GlyphSize = sizeof glyph;
    data.Map = map;
    data.Glyphs = glyph;
    alignas(BitFontClass) static unsigned char storage[sizeof(BitFontClass)];
    BitFontClass *font = (BitFontClass *)storage;    // only the fields Draw_Char reads; no font file
    font->Data = &data;
    font->Color = 0x1234;
    font->Clipping = 1;
    static unsigned short pixels[8 * 4];
    BSurface surface(8, 4, 2, pixels);
    int failures = 0;
    struct Case { int x, y; } cases[] = {{-4, 0}, {4, -2}};
    for (Case const &c : cases) {
        for (int i = 0; i < 8 * 4; ++i) pixels[i] = 0;
        tagRECT box = {0, 0, 7, 3};
        font->Set_Clip_Box(&box);
        font->Set_Surface(&surface);
        font->Draw_Char('A', c.x, c.y, -1);
        font->Release_Surface(&surface);
        for (int y = 0; y < 4; ++y) {
            for (int x = 0; x < 8; ++x) {
                bool inside = x >= c.x && x < c.x + 8 && y >= c.y && y < c.y + 4;
                if (pixels[y * 8 + x] != (inside ? 0x1234 : 0)) {
                    printf("font-selftest: character at %d,%d: pixel %d,%d is %04x\n", c.x, c.y, x, y, pixels[y * 8 + x]);
                    ++failures;
                }
            }
        }
    }
    printf("font-selftest: %s\n", failures ? "FAILED" : "passed");
    return failures ? 1 : 0;
}
