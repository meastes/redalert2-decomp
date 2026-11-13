// 0x004a4d20: function not yet identified
//
// Body: 28 bytes (frozen inventory bound).
// Referenced from 7 sites (unconditional call).
// Ghidra prototype: int __fastcall FUN_004a4d20(int *param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_004a4d20 {

extern "C" unsigned int DAT_00a40d2c;

int __fastcall FUN_004a4d20(int *param_1)
{
    int iVar1;
    int iVar2;

    iVar1 = (int)(param_1[2]);
    if (*param_1 != -1) {
        iVar2 = (int)(DAT_00a40d2c - *param_1);
        if (iVar2 < iVar1) {
            return iVar1 - iVar2;
        }
        iVar1 = (int)(0);
    }
    return iVar1;
}

}  // namespace seed_004a4d20
