// 0x006f1b30: function not yet identified
//
// Body: 47 bytes (frozen inventory bound).
// Referenced from 3 sites (unconditional call).
// Ghidra prototype: void __fastcall FUN_006f1b30(int *param_1,int param_2,int param_3)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_006f1b30 {

void __fastcall FUN_006f1b30(int *param_1, int param_2, int param_3)
{
    *param_1 = *param_1 + param_2;
    param_1[1] = param_1[1] + param_3;
    param_1[2] = param_1[2] + param_2 * -2;
    param_1[3] = param_1[3] + param_3 * -2;
    return;
}

}  // namespace seed_006f1b30
