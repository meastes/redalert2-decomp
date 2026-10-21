// 0x004084d0: function not yet identified
//
// Body: 34 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: void __fastcall FUN_004084d0(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_004084d0 {

void __fastcall FUN_004084d0(int param_1)
{
    int iVar1;

    iVar1 = (int)(*(int *)(param_1 + 0x10) * *(int *)(param_1 + 0xc) * *(int *)(param_1 + 8));
    *(int *)(param_1 + 0x14) = iVar1;
    if ((*(int *)(param_1 + 4) == 1) || (*(int *)(param_1 + 4) == 2)) {
        *(int *)(param_1 + 0x14) = iVar1 >> 2;
    }
    return;
}

}  // namespace seed_004084d0
