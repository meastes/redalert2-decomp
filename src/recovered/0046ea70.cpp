// 0x0046ea70: function not yet identified
//
// Body: 18 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: undefined4 * __fastcall FUN_0046ea70(undefined4 *param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_0046ea70 {

undefined4 * __fastcall FUN_0046ea70(undefined4 *param_1)
{
    int iVar1;
    undefined4 *puVar2;

    puVar2 = (undefined4 *)(param_1);
    for (iVar1 = 0x1a; iVar1 != 0; iVar1 = iVar1 + -1) {
        *puVar2 = 0;
        puVar2 = (undefined4 *)(puVar2 + 1);
    }
    return param_1;
}

}  // namespace seed_0046ea70
