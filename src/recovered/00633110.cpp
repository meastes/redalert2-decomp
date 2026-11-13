// 0x00633110: function not yet identified
//
// Body: 26 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: undefined4 __fastcall FUN_00633110(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_00633110 {

unsigned int __fastcall FUN_00633110(int param_1)
{
    unsigned int uVar1;

    uVar1 = (unsigned int)(1);
    if ((*(int *)(param_1 + 0x14ac) != 1) || (*(int *)(param_1 + 0x14a8) != 1)) {
        uVar1 = (unsigned int)(0);
    }
    return uVar1;
}

}  // namespace seed_00633110
