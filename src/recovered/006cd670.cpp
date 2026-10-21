// 0x006cd670: function not yet identified
//
// Body: 26 bytes (frozen inventory bound).
// Referenced from 6 sites (data).
// Ghidra prototype: undefined4 __fastcall FUN_006cd670(int *param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_006cd670 {

undefined4 __fastcall FUN_006cd670(int *param_1)
{
    int *piVar1;

    piVar1 = (int *)(**(code **)(*param_1 + 0x398))();
    if ((piVar1 != (int *)0x0) && (*piVar1 != 0)) {
        return 1;
    }
    return 0;
}

}  // namespace seed_006cd670
