// fastmath.cpp: the original translation unit re-filed as one source (Route A): the accepted
// bodies of its canonical compile group in address order, under the unit's own header
// state (its switches and includes in their original order). The module map
// manifests/original_target/modules/fastmath.json carries the addresses and the rows that
// stay in their own files.


#include "shared/fast_math.hpp"
#include "shared/crt_memory.hpp"


// float Fast_Sqrt(double value) (0x004BA410)
// The double face of the table square root (TibSun fastmath::sqrt): no more
// precision than the float function it expands.

float __cdecl Fast_Sqrt(double value)
{
    return (float)Fast_Sqrt_Float_004BA830((float)value);
}


float __cdecl Fast_Asin_004ba550(double value)
{
    float number = (float)value;
    int index = (int)((number + 1.0f) * -2048.0f);
    return unknown_asin_table_80bdd4[-index];
}


float __cdecl Fast_Acos_004ba580(double value)
{
    float number = (float)value;
    int index = (int)((number + 1.0f) * -2048.0f);
    return (float)(1.5707963267948966 - unknown_asin_table_80bdd4[-index]);
}


// ?Fast_Atan@@YAMN@Z (0x004BA5B0)
// Arctangent from the 0x1001-entry table (pi/2 beyond it), sign from value.

float __cdecl Fast_Atan(double value)
{
    float number = (float)value;
    int index = abs((int)(number / unknown_atan_step_817df8));
    float result;
    if (index < 0x1001) {
        result = unknown_atan_table_813df4[index];
    } else {
        result = 1.5707964f;
    }
    if (number < 0.0f) {
        result = -result;
    }
    return result;
}


// ?Fast_Atan2@@YAMNN@Z (0x004BA600)
// Arctangent of y / x over the full circle (0 for the origin).

float __cdecl Fast_Atan2(double y, double x)
{
    float fx = (float)x;
    float fy = (float)y;
    if (fx == 0.0f) {
        if (fy == 0.0f) {
            return 0.0f;
        }
        if (fy > 0.0f) {
            return 1.5707964f;
        }
        return -1.5707964f;
    }
    int index = abs((int)(fy / fx / unknown_atan_step_817df8));
    float result;
    if (index < 0x1001) {
        result = unknown_atan_table_813df4[index];
    } else {
        result = 1.5707964f;
    }
    if (fx < 0.0f) {
        result = (float)(3.141592653589793 - result);
    }
    if (fy < 0.0f) {
        result = -result;
    }
    return result;
}


// void Init_Sqrt_Table_004ba6f0() (0x004BA6F0)
// Builds the square-root mantissa table 0x00817DFC (TibSun fastmath.cpp
// init_sqrt_tab, the Graphics Gems III two-half build loop retargeted to
// float): the first half for an even exponent, the second for an odd one.


void Init_Sqrt_Table_004ba6f0()
{
    short i;
    float value;
    unsigned int *fi = (unsigned int *)&value;

    for (i = 0; i != 0x2000; i++) {
        value = 0;
        *fi = (i << 10) | (127 << 23);
        value = Fast_Sqrt(value);
        unknown_sqrt_table_817dfc[i] = *fi & 0x7fffff;

        value = 0;
        *fi = (i << 10) | (128 << 23);
        value = Fast_Sqrt(value);
        unknown_sqrt_table_817dfc[i + 0x2000] = *fi & 0x7fffff;
    }
}


// The callee pops one 4-byte float argument. Original C++ declaration
// and non-stack calling-convention details remain unresolved.
union RootFloatBits { float Value; unsigned int Bits; };
float __stdcall Fast_Sqrt_Float_004BA830(float value)
{
    if (value == 0.0f) return 0.0f;
    float absolute = value <= 0.0f ? value * -1.0 : value;
    RootFloatBits &number = *(RootFloatBits *)&absolute;
    short exponent = (short)((number.Bits >> 23) - 127);
    unsigned int mantissa = number.Bits & 0x7fffff;
    if (exponent & 1) mantissa |= 0x800000;
    exponent >>= 1;
    number.Bits = (exponent + 127) * 0x800000 + unknown_sqrt_table_817dfc[mantissa >> 10];
    return absolute;
}
