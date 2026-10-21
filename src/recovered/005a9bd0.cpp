// 0x005a9bd0: function not yet identified
//
// Body: 25 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __fastcall FUN_005a9bd0(undefined1 *param_1,int param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_005a9bd0 {

void __fastcall FUN_005a9bd0(undefined1 *param_1, int param_2)
{
    undefined1 uVar1;
    undefined1 *puVar2;

    puVar2 = (undefined1 *)(param_1 + param_2 + -1);
    if (param_1 < puVar2) {
        do {
            uVar1 = (undefined1)(*param_1);
            *param_1 = *puVar2;
            param_1 = (undefined1 *)(param_1 + 1);
            *puVar2 = uVar1;
            puVar2 = (undefined1 *)(puVar2 + -1);
        } while (param_1 < puVar2);
    }
    return;
}

}  // namespace seed_005a9bd0
