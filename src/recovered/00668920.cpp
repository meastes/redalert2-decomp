// 0x00668920: function not yet identified
//
// Body: 21 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: bool __fastcall FUN_00668920(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00668920 {

bool __fastcall FUN_00668920(int param_1)
{
    uint uVar1;

    uVar1 = (uint)(*(int *)(param_1 + 0x2c) + 1);
    *(uint *)(param_1 + 0x2c) = uVar1;
    return uVar1 < *(uint *)(*(int *)(param_1 + 0x24) + 0xa0);
}

}  // namespace seed_00668920
