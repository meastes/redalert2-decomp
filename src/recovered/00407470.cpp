// 0x00407470: function not yet identified
//
// Body: 16 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: int __fastcall FUN_00407470(undefined4 *param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00407470 {

int __fastcall FUN_00407470(undefined4 *param_1)
{
    int iVar1;

    iVar1 = (int)(0);
    for (param_1 = (undefined4 *)*param_1; param_1 != (undefined4 *)0x0;
            param_1 = (undefined4 *)*param_1) {
        iVar1 = (int)(iVar1 + 1);
    }
    return iVar1;
}

}  // namespace seed_00407470
