// 0x006809d0: function not yet identified
//
// Body: 17 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __thiscall FUN_006809d0(int param_1,undefined4 param_2,undefined4 param_3)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_006809d0 {

struct Owner_006809d0 { void FUN_006809d0(undefined4 param_2, undefined4 param_3); };

void Owner_006809d0::FUN_006809d0(undefined4 param_2, undefined4 param_3)
{
    int param_1 = (int)this;
    *(undefined4 *)(param_1 + 0x2c) = param_2;
    *(undefined4 *)(param_1 + 0x30) = param_3;
    return;
}

}  // namespace seed_006809d0
