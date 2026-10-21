// 0x004584d0: function not yet identified
//
// Body: 49 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __thiscall FUN_004584d0(int param_1,int param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_004584d0 {

struct Owner_004584d0 { void FUN_004584d0(int param_2, undefined4 param_3, undefined4 param_4, undefined4 param_5); };

void Owner_004584d0::FUN_004584d0(int param_2, undefined4 param_3, undefined4 param_4, undefined4 param_5)
{
    int param_1 = (int)this;
    int iVar1;

    iVar1 = (int)(param_1 + param_2 * 0xc);
    *(undefined4 *)(iVar1 + 0xc8c) = param_3;
    *(undefined4 *)(param_1 + (param_2 * 3 + 0x324) * 4) = param_4;
    *(undefined4 *)(iVar1 + 0xc94) = param_5;
    return;
}

}  // namespace seed_004584d0
