// 0x004052f0: function not yet identified
//
// Body: 9 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: void __fastcall FUN_004052f0(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_004052f0 {

void __fastcall FUN_004052f0(int param_1)
{
    *(unsigned int *)(param_1 + 0x18) = *(unsigned int *)(param_1 + 0x18) | 8;
    return;
}

}  // namespace seed_004052f0
