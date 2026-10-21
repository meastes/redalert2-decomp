// 0x007311a0: function not yet identified
//
// Body: 11 bytes (frozen inventory bound).
// Referenced from 3 sites (unconditional call).
// Ghidra prototype: undefined4 __fastcall FUN_007311a0(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_007311a0 {

undefined4 __fastcall FUN_007311a0(int param_1)
{
    undefined4 uVar1;

    uVar1 = (undefined4)(*(undefined4 *)(param_1 + 0x2c));
    *(undefined4 *)(param_1 + 0x2c) = 0;
    return uVar1;
}

}  // namespace seed_007311a0
