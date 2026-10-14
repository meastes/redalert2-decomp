// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "assets/Bytes.hpp"
namespace ra2 {
struct ShpFrame {
    int x=0,y=0,width=0,height=0;
    Bytes pixels; // Exact cropped dimensions; no OpenRA export padding.
};
struct ShpImage {
    int width=0,height=0;
    std::vector<ShpFrame> frames;
};
// Bounded TS/RA2 format-3 scanlines, as used by the stock TREE01.
// Reference interpretation: OpenRA ShpTSLoader/RLEZerosCompression, GPLv3+.
ShpImage readShp(const Data&);
}
