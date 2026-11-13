// 0x004cde90: function not yet identified
//
// Body: 22 bytes (frozen inventory bound).
// Referenced from 8 sites (unconditional call).
// Ghidra prototype: int __fastcall FUN_004cde90(int *param_1)
// Callees with accepted source:
//   FUN_00795940 -> src/recovered/00795940.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_004cde90 {

extern void __stdcall FUN_00795940(unsigned int param_1);

int __fastcall FUN_004cde90(int *param_1)
{
    if (*param_1 == 0) {
        FUN_00795940((unsigned int)(0x80004003));
    }
    return *param_1;
}

}  // namespace seed_004cde90
