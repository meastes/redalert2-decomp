// 0x00611170: function not yet identified
//
// Body: 14 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: undefined4 __fastcall FUN_00611170(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00611170 {

undefined4 __fastcall FUN_00611170(int param_1)
{
    return *(undefined4 *)(*(int *)**(undefined4 **)(param_1 + 4) + 0x1b4);
}

}  // namespace seed_00611170
