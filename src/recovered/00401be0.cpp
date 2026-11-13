// 0x00401be0: function not yet identified
//
// Body: 22 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __fastcall FUN_00401be0(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00401be0 {

void __fastcall FUN_00401be0(int param_1)
{
    unsigned int *puVar1;

    for (puVar1 = *(unsigned int **)(param_1 + 0xc); puVar1 != (unsigned int *)(param_1 + 0xc);
            puVar1 = (unsigned int *)*puVar1) {
        puVar1[6] = 0;
    }
    return;
}

}  // namespace seed_00401be0
