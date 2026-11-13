// 0x004b25c0: function not yet identified
//
// Body: 19 bytes (frozen inventory bound).
// Referenced from 2 sites (unconditional call).
// Ghidra prototype: void __fastcall FUN_004b25c0(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_004b25c0 {

void __fastcall FUN_004b25c0(int param_1)
{
    if (*(int *)(param_1 + 0x20) != 0) {
        *(unsigned int *)(*(int *)(param_1 + 0x20) + 0x5c4) = 0;
        *(unsigned int *)(param_1 + 0x20) = 0;
    }
    return;
}

}  // namespace seed_004b25c0
