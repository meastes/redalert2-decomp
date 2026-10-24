// void WaveClass::unknown_func_721cc0() (0x00721CC0)
// The offsets of the eight neighbours of a pixel on the current surface
// (rows are Stride / 2 pixels), and the offset of the wave's direction
// repeated once, twice and three times.
#include "shared/wave.hpp"
#include "shared/surface.hpp"
// @ref ?unknown_surface_83995c@@3PAVSurface@@A=0083995c

void WaveClass::unknown_func_721cc0()
{
    int row = unknown_surface_83995c->Stride() >> 1;
    unknown_174[0] = -row;
    unknown_174[1] = 1 - row;
    unknown_174[2] = 1;
    unknown_174[3] = row + 1;
    unknown_174[4] = row;
    unknown_174[5] = row - 1;
    unknown_174[6] = -1;
    unknown_174[7] = -1 - row;
    unknown_1d0 = 0;
    unknown_1d4 = 0;
    int *step = &unknown_174[unknown_194];
    unknown_1d8[0] = *step;
    unknown_1d8[1] = *step;
    unknown_1d8[2] = *step;
    unknown_1d8[3] = *step;
    unknown_1d8[4] = *step;
    unknown_1ec[0] = *step << 1;
    unknown_1ec[1] = *step << 1;
    unknown_1ec[2] = *step << 1;
    unknown_1f8[0] = *step * 3;
    unknown_1f8[1] = *step * 3;
    unknown_1f8[2] = *step * 3;
}
