// 0x006d4390: function not yet identified
//
// Body: 30 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: undefined4 __fastcall FUN_006d4390(int param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_006d4390 {

unsigned int __fastcall FUN_006d4390(int param_1)
{
    int iVar1;

    iVar1 = (int)(*(int *)(param_1 + 0x98));
    if (((iVar1 != 2) && (iVar1 != 10)) && (iVar1 != 5)) {
        return 0;
    }
    return 1;
}

}  // namespace seed_006d4390
