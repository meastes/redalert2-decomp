// 0x00406660: function not yet identified
//
// Body: 22 bytes (frozen inventory bound).
// Referenced from 3 sites (unconditional call).
// Ghidra prototype: undefined4 __fastcall FUN_00406660(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00406660 {

unsigned int __fastcall FUN_00406660(int param_1)
{
    unsigned int uVar1;

    uVar1 = (unsigned int)(1);
    if (((*(unsigned char *)(param_1 + 0x10) & 1) == 0) || (*(int *)(param_1 + 0x4c) != 0)) {
        uVar1 = (unsigned int)(0);
    }
    return uVar1;
}

}  // namespace seed_00406660
