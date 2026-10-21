// 0x00594d20: function not yet identified
//
// Owner: MissionClass, virtual slot 119 (vtable +0x1dc) (from RTTI/vtables).
// Body: 83 bytes (frozen inventory bound).
// Referenced from 3 sites (data, unconditional call).
// Ghidra prototype: void __thiscall FUN_00594d20(int param_1,int param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00594d20 {

struct Owner_00594d20 { void FUN_00594d20(int param_2, int unused_1, int unused_2); };

void Owner_00594d20::FUN_00594d20(int param_2, int unused_1, int unused_2)
{
    int param_1 = (int)this;
    int iVar1;

    iVar1 = (int)(*(int *)(param_1 + 0x98));
    if (((iVar1 != 0x1c) || (param_2 != 5)) && (iVar1 != 0x13)) {
        if (*(int *)(param_1 + 0xa0) != -1) {
            *(int *)(param_1 + 0x98) = param_2;
            *(int *)(param_1 + 0x9c) = *(int *)(param_1 + 0xa0);
            *(undefined1 *)(param_1 + 0xa4) = 0;
            return;
        }
        *(int *)(param_1 + 0x9c) = iVar1;
        *(int *)(param_1 + 0x98) = param_2;
        *(undefined1 *)(param_1 + 0xa4) = 0;
    }
    return;
}

}  // namespace seed_00594d20
