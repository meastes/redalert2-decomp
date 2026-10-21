// 0x006d3eb0: function not yet identified
//
// Body: 17 bytes (frozen inventory bound).
// Referenced from 4 sites (data).
// Ghidra prototype: undefined4 FUN_006d3eb0(undefined4 param_1,undefined4 *param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_006d3eb0 {

extern "C" undefined4 _DAT_00ac0148;

undefined4 __stdcall FUN_006d3eb0(undefined4 param_1, undefined4 *param_2)
{
    *param_2 = _DAT_00ac0148;
    return 0;
}

}  // namespace seed_006d3eb0
