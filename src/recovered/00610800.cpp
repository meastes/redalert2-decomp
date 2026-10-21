// 0x00610800: function not yet identified
//
// Body: 9 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __thiscall FUN_00610800(undefined4 *param_1,undefined4 param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00610800 {

struct Owner_00610800 { void FUN_00610800(undefined4 param_2); };

void Owner_00610800::FUN_00610800(undefined4 param_2)
{
    undefined4 * param_1 = (undefined4 *)this;
    *param_1 = param_2;
    return;
}

}  // namespace seed_00610800
