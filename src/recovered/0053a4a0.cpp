// 0x0053a4a0: function not yet identified
//
// Body: 23 bytes (frozen inventory bound).
// Referenced from 3 sites (data, unconditional call).
// Ghidra prototype: undefined4 __fastcall FUN_0053a4a0(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_0053a4a0 {

undefined4 __fastcall FUN_0053a4a0(int param_1)
{
    if (*(int *)(param_1 + 0x44) <= *(int *)(param_1 + 0x16c)) {
        return 0;
    }
    return *(undefined4 *)(*(int *)(param_1 + 0x38) + *(int *)(param_1 + 0x16c) * 4);
}

}  // namespace seed_0053a4a0
