// 0x004016b0: function not yet identified
//
// Body: 60 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __fastcall FUN_004016b0(int *param_1,int param_2,int param_3)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_004016b0 {

void __fastcall FUN_004016b0(int *param_1, int param_2, int param_3)
{
    int iVar1;
    unsigned int uVar2;

    iVar1 = (int)(*param_1 + param_2 * 0x24);
    uVar2 = (unsigned int)(*(unsigned int *)(param_3 + 8));
    *(unsigned int *)(iVar1 + 0x1c) = 0;
    *(unsigned int *)(iVar1 + 0x18) = uVar2;
    if (*(int *)(param_3 + 0xc) == 2) {
        *(unsigned int *)(iVar1 + 0x1c) = 1;
    }
    if (*(int *)(param_3 + 0x10) == 2) {
        *(unsigned int *)(iVar1 + 0x1c) = *(unsigned int *)(iVar1 + 0x1c) | 4;
    }
    return;
}

}  // namespace seed_004016b0
