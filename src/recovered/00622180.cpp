// 0x00622180: function not yet identified
//
// Body: 30 bytes (frozen inventory bound).
// Referenced from 4 sites (unconditional call).
// Ghidra prototype: void __thiscall FUN_00622180(undefined4 *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4, undefined4 param_5)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00622180 {

struct Owner_00622180 { void FUN_00622180(undefined4 param_2, undefined4 param_3, undefined4 param_4, undefined4 param_5); };

void Owner_00622180::FUN_00622180(undefined4 param_2, undefined4 param_3, undefined4 param_4, undefined4 param_5)
{
    undefined4 * param_1 = (undefined4 *)this;
    *param_1 = param_2;
    param_1[1] = param_3;
    param_1[2] = param_4;
    param_1[3] = param_5;
    return;
}

}  // namespace seed_00622180
