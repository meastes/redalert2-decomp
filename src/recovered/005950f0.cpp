// 0x005950f0: function not yet identified
//
// Body: 35 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: int __fastcall FUN_005950f0(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_005950f0 {

extern "C" undefined4 DAT_00a40d2c;

int __fastcall FUN_005950f0(int param_1)
{
    int iVar1;
    int iVar2;

    iVar1 = (int)(*(int *)(param_1 + 0xb8));
    if (*(int *)(param_1 + 0xb0) != -1) {
        iVar2 = (int)(DAT_00a40d2c - *(int *)(param_1 + 0xb0));
        if (iVar2 < iVar1) {
            return iVar1 - iVar2;
        }
        iVar1 = (int)(0);
    }
    return iVar1;
}

}  // namespace seed_005950f0
