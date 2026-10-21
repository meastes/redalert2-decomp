// 0x004084c0: function not yet identified
//
// Body: 14 bytes (frozen inventory bound).
// Referenced from 2 sites (unconditional call).
// Ghidra prototype: void __fastcall FUN_004084c0(undefined4 *param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_004084c0 {

void __fastcall FUN_004084c0(undefined4 *param_1)
{
    int iVar1;

    for (iVar1 = 8; iVar1 != 0; iVar1 = iVar1 + -1) {
        *param_1 = 0;
        param_1 = (undefined4 *)(param_1 + 1);
    }
    return;
}

}  // namespace seed_004084c0
