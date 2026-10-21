// 0x00408dd0: function not yet identified
//
// Body: 6 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: undefined4 __fastcall FUN_00408dd0(int param_1,undefined4 param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00408dd0 {

undefined4 __fastcall FUN_00408dd0(int param_1, undefined4 param_2)
{
    *(undefined4 *)(param_1 + 0x18) = param_2;
    return 0;
}

}  // namespace seed_00408dd0
