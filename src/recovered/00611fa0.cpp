// 0x00611fa0: function not yet identified
//
// Body: 36 bytes (frozen inventory bound).
// Referenced from 3 sites (unconditional call).
// Ghidra prototype: void __thiscall FUN_00611fa0(int param_1,int param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00611fa0 {

struct Owner_00611fa0 { void FUN_00611fa0(int param_2); };

void Owner_00611fa0::FUN_00611fa0(int param_2)
{
    int param_1 = (int)this;
    int iVar1;

    *(undefined1 *)(param_2 + 0xc) = 0;
    iVar1 = (int)(*(int *)(param_1 + 0xa8) + -1);
    *(int *)(param_1 + 0xa8) = iVar1;
    if (iVar1 == 0) {
        *(undefined4 *)(param_1 + 0xb0) = 0xffffffff;
    }
    return;
}

}  // namespace seed_00611fa0
