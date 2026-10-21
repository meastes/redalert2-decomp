// 0x004072e0: function not yet identified
//
// Body: 16 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: int __fastcall FUN_004072e0(undefined4 *param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_004072e0 {

int __fastcall FUN_004072e0(undefined4 *param_1)
{
    undefined4 *puVar1;
    int iVar2;

    iVar2 = (int)(0);
    for (puVar1 = (undefined4 *)*param_1; puVar1 != param_1; puVar1 = (undefined4 *)*puVar1) {
        iVar2 = (int)(iVar2 + 1);
    }
    return iVar2;
}

}  // namespace seed_004072e0
