// Westwood's multi-precision integer library (MPMath.cpp, 0x005A7530+).
//
// Numbers are little-endian arrays of 32-bit digits; every routine takes
// the precision (digit count) last. The routines are __fastcall (first two
// arguments in ECX/EDX). Only the declarations used by recovered source are
// listed; their bodies are not recovered yet.
#ifndef RA2_SHARED_MPMATH_HPP
#define RA2_SHARED_MPMATH_HPP

class Straw;

typedef unsigned long digit;

int __fastcall XMP_Fetch_Prime_Size();                                               // 0x005A7540
unsigned short const * __fastcall XMP_Fetch_Prime_Table();                           // 0x005A7530
int __fastcall XMP_DER_Encode(digit const *from, unsigned char *output, int precision);         // 0x005A7610
void __fastcall XMP_DER_Decode(digit *result, unsigned char const *input, int precision);       // 0x005A76D0
void __fastcall XMP_Shift_Left_Bits(digit *number, int bits, int precision);                    // 0x005A7B00
void __fastcall XMP_Init(digit *number, digit value, int precision);                            // 0x005A7CA0
int __fastcall XMP_Count_Bits(digit const *number, int precision);                              // 0x005A7CC0
int __fastcall XMP_Compare(digit const *left, digit const *right, int precision);               // 0x005A7D40
bool __fastcall XMP_Add(digit *result, digit const *left, digit const *right, bool carry, int precision);   // 0x005A7D90
bool __fastcall XMP_Add_Int(digit *result, digit const *left, digit right, bool carry, int precision);     // 0x005A7E00
bool __fastcall XMP_Sub_Int(digit *result, digit const *left, unsigned short right, bool borrow, int precision);    // 0x005A7EC0
int __fastcall XMP_Unsigned_Mult_Int(digit *product, digit const *multiplicand, unsigned short multiplier, int precision);  // 0x005A80F0
int __fastcall XMP_Unsigned_Mult(digit *product, digit const *multiplicand, digit const *multiplier, int precision);  // 0x005A8340
unsigned short __fastcall XMP_Unsigned_Div_Int(digit *quotient, digit const *dividend, unsigned short divisor, int precision); // 0x005A8540
void __fastcall XMP_Inverse_A_Mod_B(digit *result, digit const *number, digit const *modulus, int precision);       // 0x005A8AA0
int __fastcall XMP_Exponent_Mod(digit *result, digit const *base, digit const *exponent, digit const *modulus, int precision);   // 0x005A9860
void __fastcall XMP_Randomize(digit *result, Straw &rng, digit const *minval, digit const *maxval, int precision);   // 0x005AA1A0
bool __fastcall XMP_Is_Prime(digit const *number, int precision);                               // 0x005AA380

#endif
