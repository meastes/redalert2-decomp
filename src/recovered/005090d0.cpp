// 0x005090d0: function not yet identified
//
// Body: 35 bytes (frozen inventory bound).
// Referenced from 3 sites (unconditional call).
// Ghidra prototype: undefined4 __fastcall FUN_005090d0(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_005090d0 {

undefined4 __fastcall FUN_005090d0(int param_1)
{
    int iVar1;

    iVar1 = (int)(*(int *)(param_1 + 0x5ac));
    if ((((iVar1 != 0x1b) && (iVar1 != 0x1c)) && (iVar1 != 0x1d)) && (iVar1 != 0x1e)) {
        return 0;
    }
    return 1;
}

}  // namespace seed_005090d0
