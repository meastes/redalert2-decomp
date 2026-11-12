// 0x004f5b30: function not yet identified
//
// Body: 10 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: float10 __fastcall FUN_004f5b30(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_004f5b30 {

long double __fastcall FUN_004f5b30(int param_1)
{
    return (long double)*(float *)(*(int *)(param_1 + 0x34) + 0x148);
}

}  // namespace seed_004f5b30
