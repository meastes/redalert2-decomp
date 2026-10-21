// 0x00612b50: function not yet identified
//
// Body: 54 bytes (frozen inventory bound).
// Referenced from 5 sites (unconditional call).
// Ghidra prototype: void __thiscall FUN_00612b50(int param_1,char param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00612b50 {

struct Owner_00612b50 { void FUN_00612b50(char param_2); };

void Owner_00612b50::FUN_00612b50(char param_2)
{
    int param_1 = (int)this;
    int iVar1;
    int iVar2;

    *(undefined4 *)(param_1 + 0xb4) = 0xffffffff;
    if (param_2 != '\0') {
        iVar1 = (int)(*(int *)(param_1 + 0x30));
        iVar2 = (int)(0);
        if (0 < iVar1) {
            do {
                iVar2 = (int)(iVar2 + 1);
                *(undefined4 *)(*(int *)(*(int *)(param_1 + 0x24) + -4 + iVar2 * 4) + 0x74) = 0xffffffff;
            } while (iVar2 < iVar1);
        }
        *(undefined4 *)(param_1 + 0xac) = 0xffffffff;
    }
    return;
}

}  // namespace seed_00612b50
