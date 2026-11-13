// 0x00595bc0: function not yet identified
//
// Body: 45 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: void __fastcall FUN_00595bc0(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00595bc0 {

void __fastcall FUN_00595bc0(int param_1)
{
    if (((param_1 != 0) && (*(int *)(param_1 + 4) != 0)) && (*(int *)(param_1 + 8) != 0)) {
        *(int *)(*(int *)(param_1 + 8) + 4) = *(int *)(param_1 + 4);
        *(unsigned int *)(*(int *)(param_1 + 4) + 8) = *(unsigned int *)(param_1 + 8);
        *(unsigned int *)(param_1 + 8) = 0;
        *(unsigned int *)(param_1 + 4) = 0;
    }
    return;
}

}  // namespace seed_00595bc0
