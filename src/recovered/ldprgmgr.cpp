// ldprgmgr.cpp: the original translation unit re-filed as one source (Route A): the accepted
// bodies of its canonical compile group in address order, under the unit's own header
// state (its switches and includes in their original order). The module map
// manifests/original_target/modules/ldprgmgr.json carries the addresses and the rows that
// stay in their own files.


#define RA2_LOAD_PROGRESS_RECTS
#include "shared/shape_file.hpp"
#include "shared/unknown_geometry.hpp"
#include "shared/unknown_globals.hpp"
#include "shared/rect.hpp"
#include "shared/mix_file_class.hpp"
#include "shared/cc_file_class.hpp"
#include "shared/id_source.hpp"
#include "shared/cd.hpp"
#include "shared/text_print.hpp"
#include "shared/hicolor.hpp"
#include "shared/win32_api.hpp"


// Unknown535910 0x005359E0/0x00535AB0 read the three areas as Rects.
// Header-static dynamic initializers of the unit at 0x00535720: the shape_file.hpp empty rect and the
// shared/unknown_geometry.hpp constants (0x00535720-0x00535901); the other
// drafts of this plan are emitted by these includes.


// Dynamic initializer (0x00535740, _$E) of diagonal from the header(s) included
// by HeaderStatics_empty_rect_init_00535720.cpp; no source of its own.


// Dynamic initializer (0x00535770, _$E) of b from the header(s) included
// by HeaderStatics_empty_rect_init_00535720.cpp; no source of its own.


// Dynamic initializer (0x00535790, _$E) of c from the header(s) included
// by HeaderStatics_empty_rect_init_00535720.cpp; no source of its own.


// Dynamic initializer (0x005357B0, _$E) of angle45 from the header(s) included
// by HeaderStatics_empty_rect_init_00535720.cpp; no source of its own.


// Dynamic initializer (0x005357D0, _$E) of angle60 from the header(s) included
// by HeaderStatics_empty_rect_init_00535720.cpp; no source of its own.


// Dynamic initializer (0x005357F0, _$E) of angle90 from the header(s) included
// by HeaderStatics_empty_rect_init_00535720.cpp; no source of its own.


// Dynamic initializer (0x00535810, _$E) of g from the header(s) included
// by HeaderStatics_empty_rect_init_00535720.cpp; no source of its own.


// Dynamic initializer (0x00535850, _$E) of h from the header(s) included
// by HeaderStatics_empty_rect_init_00535720.cpp; no source of its own.


// Dynamic initializer (0x00535880, _$E) of i from the header(s) included
// by HeaderStatics_empty_rect_init_00535720.cpp; no source of its own.


// Dynamic initializer (0x005358B0, _$E) of j from the header(s) included
// by HeaderStatics_empty_rect_init_00535720.cpp; no source of its own.


// Dynamic initializer (0x005358E0, _$E) of k from the header(s) included
// by HeaderStatics_empty_rect_init_00535720.cpp; no source of its own.


// Dynamic initializer (0x005358F0, _$E) of l from the header(s) included
// by HeaderStatics_empty_rect_init_00535720.cpp; no source of its own.


// Unknown535910 *Unknown_00535910() -- 0x00535910
// Makes the loading progress object once and returns it.

Unknown535910 *Unknown_00535910()
{
    if (unknown_load_progress_a6e7c4 == 0) {
        unknown_load_progress_a6e7c4 = new Unknown535910;
    }
    return unknown_load_progress_a6e7c4;
}


// void Unknown_00535970() -- 0x00535970
// Releases and deletes the loading progress object.

void Unknown_00535970()
{
    if (unknown_load_progress_a6e7c4 != 0) {
        unknown_load_progress_a6e7c4->Unknown_00536E20();
        delete unknown_load_progress_a6e7c4;
    }
    unknown_load_progress_a6e7c4 = 0;
}


// Unknown535910::Unknown535910() -- 0x005359A0

Unknown535910::Unknown535910()
{
    LoadMix = 0;
    unknown_38 = 0;
    unknown_3c = 0;
    unknown_40 = 0;
    unknown_44 = 0;
    unknown_48 = 0;
    unknown_4c = false;
    unknown_4d = false;
    unknown_4e = false;
    unknown_50 = 0;
    unknown_54 = 0;
    unknown_58 = 0;
    unknown_5c = 0;
}


// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright 2026 ra2-decomp contributors
// Copyright 2025 Electronic Arts Inc.
// Derived from Electronic Arts source code; EA's GPL Section 7 terms apply (COPYING.md).
// void Unknown535910::Unknown_005359E0() -- 0x005359E0
// Places the loading screen's three areas by the screen size: in a campaign
// the title bar (+0x08), picture (+0x18) and text bar (+0x28) stacked and
// centred; otherwise only the picture, centred.
// from ra2-decomp 0x00552B10 (LoadProgressManager::Compute_Rects, src/ldprgmgr.cpp)

void Unknown535910::Unknown_005359E0()
{
    int render_width = unknown_8523e0;
    bool low_res = render_width == 640;
    int width = low_res ? unknown_screen_widths_7add68[0] : unknown_screen_widths_7add68[1];
    if (unknown_game_mode_a3d298 == 0) {
        int height = (low_res ? unknown_screen_heights_7add74[0] : unknown_screen_heights_7add74[1]) - 80;
        int x = (render_width - width) / 2;
        int y = (unknown_8523e4 - height - 80) / 2;
        unknown_28.Width = unknown_18.Width = unknown_08.Width = width;
        unknown_18.X = unknown_08.X = x;
        unknown_08.Y = y;
        unknown_08.Height = 40;
        y += 40;
        unknown_18.Y = y;
        unknown_28.X = x;
        unknown_18.Height = height;
        y += height;
        unknown_28.Y = y;
        unknown_28.Height = 40;
    } else {
        int height = low_res ? unknown_screen_heights_7add74[0] : unknown_screen_heights_7add74[1];
        unknown_18.Set((render_width - width) / 2, (unknown_8523e4 - height) / 2, width, height);
    }
}


// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright 2026 ra2-decomp contributors
// Copyright 2025 Electronic Arts Inc.
// Derived from Electronic Arts source code; EA's GPL Section 7 terms apply (COPYING.md).
// Point2D Unknown535910::Unknown_00535AB0() -- 0x00535AB0
// The loading screen's text position: in a campaign inside the text bar,
// otherwise offset from the picture's corner, both by the screen size.
// from ra2-decomp 0x00552BE0 (LoadProgressManager::Text_Origin, src/ldprgmgr.cpp)

Point2D __fastcall Unknown_Point_Copy_006F1AE0(Point2D const *source);

Point2D Unknown535910::Unknown_00535AB0()
{
    Point2D p;
    if (unknown_game_mode_a3d298 == 0) {
        p.X = unknown_28.X;
        if (unknown_8523e0 == unknown_screen_widths_7add68[0]) {
            p.X += 0x54;
        } else {
            p.X += 0xa4;
        }
        p.Y = unknown_28.Y + 7;
    } else {
        p = Unknown_Point_Copy_006F1AE0((Point2D const *)&unknown_18);
        if (unknown_8523e0 == unknown_screen_widths_7add68[0]) {
            p.X += 0xc;
            p.Y += 0x100;
        } else {
            p.X += 0x10;
            p.Y += 0x141;
        }
    }
    return p;
}


// int Unknown535910::Unknown_00535B60() -- 0x00535B60
// The name width (-1 in a campaign).

int Unknown535910::Unknown_00535B60()
{
    int width = -1;
    if (unknown_game_mode_a3d298 != 0) {
        width = unknown_8523e0 == unknown_screen_widths_7add68[0] ? 326 : 406;
    }
    return width;
}


// void Unknown535910::Unknown_00535B90() -- 0x00535B90
// Opens LOAD.MIX once and loads the loading-screen art.

void Unknown535910::Unknown_00535B90()
{
    if (LoadMix == 0) {
        LoadMix = new MixFileClass("LOAD.MIX", &FastKey);
        if (LoadMix == 0) {
            return;
        }
    }
    if (unknown_game_mode_a3d298 == 0) {
        Unknown_006f24a0(unknown_id_source_a3d290->unknown_2239 == 0);
    } else {
        Unknown_006f25c0();
    }
}


// Rect __fastcall Unknown_00536b80() -- 0x00536B80

Rect __fastcall Unknown_00536b80()
{
    Rect area;
    if (unknown_8523e0 == unknown_screen_widths_7add68[0]) {
        area = Rect(16, 126, 318, 104);
    } else {
        area = Rect(20, 158, 398, 130);
    }
    if (unknown_8523e0 >= unknown_screen_widths_7add68[1]) {
        area.X += (unknown_8523e0 - unknown_screen_widths_7add68[1]) / 2;
        area.Y += (unknown_8523e4 - unknown_screen_heights_7add74[1]) / 2;
    }
    return area;
}


// Rect __fastcall Unknown_00536c00() -- 0x00536C00

Rect __fastcall Unknown_00536c00()
{
    Rect area;
    if (unknown_8523e0 == unknown_screen_widths_7add68[0]) {
        area = Rect(16, 235, 200, 20);
    } else {
        area = Rect(20, 300, 200, 20);
    }
    if (unknown_8523e0 >= unknown_screen_widths_7add68[1]) {
        area.X += (unknown_8523e0 - unknown_screen_widths_7add68[1]) / 2;
        area.Y += (unknown_8523e4 - unknown_screen_heights_7add74[1]) / 2;
    }
    return area;
}


// void __fastcall Unknown_00536c70(text, surface, x, y, width, flags, fill) -- 0x00536C70

void __fastcall Unknown_00536c70(wchar_t const *text, Surface *surface, int x, int y, int width, int flags, bool fill)
{
    int text_width = 0;
    int text_height = 0;
    BitFont->Get_Text_Area(text, &text_width, &text_height, width);
    if (fill) {
        text_width = width;
    }
    Rect area;
    area = Rect(x, y, text_width, text_height);
    if (flags & 1) {
        area.X = (width - text_width) / 2 + x;
    } else if (flags & 2) {
        area.X = x - text_width + width;
    }
    Unknown_Rect_Shrink_006F1B00(&area, -4);
    Unknown_005feb60(&area, surface, 0, 0x9F);
}


// void __fastcall Unknown_00536d30(text, surface, area, color, flags) -- 0x00536D30

void __fastcall Unknown_00536d30(wchar_t const *text, Surface *surface, Rect const &area, unsigned short color, int flags)
{
    RECT rect;
    rect.left = area.X;
    rect.top = area.Y;
    rect.right = area.X + area.Width;
    rect.bottom = area.Y + area.Height;
    RGBClass rgb = Unpack_Hicolor_Pixel(color);
    OwnerDraw::unknown_draw_text_5fe020(surface, text, &rect, BitFont, rgb.Red | (rgb.Green << 8) | (rgb.Blue << 16), flags, 12, 0, 0, 0);
}
