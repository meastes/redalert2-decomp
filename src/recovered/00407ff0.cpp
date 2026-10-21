// 0x00407ff0: function not yet identified
//
// Body: 28 bytes (frozen inventory bound).
// Referenced from 7 sites (unconditional call).
// Ghidra prototype: undefined4 __fastcall FUN_00407ff0(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00407ff0 {

undefined4 __fastcall FUN_00407ff0(int param_1)
{
    if (((*(byte *)(param_1 + 0xc) & 1) != 0) &&
          (*(int *)(*(int *)(param_1 + 0x14) + 0x14) != *(int *)(*(int *)(param_1 + 0x14) + 0x18))) {
        return 1;
    }
    return 0;
}

}  // namespace seed_00407ff0
