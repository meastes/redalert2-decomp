// 0x006eb160: function not yet identified
//
// Body: 9 bytes (frozen inventory bound).
// Referenced from 7 sites (unconditional call).
// Ghidra prototype: void __fastcall FUN_006eb160(int *param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_006eb160 {

void __fastcall FUN_006eb160(int *param_1)
{
    *(undefined1 *)((int)param_1 + 0x2d) = 1;
                                        /* WARNING: Could not recover jumptable at 0x006eb166. Too many branches */
                                        /* WARNING: Treating indirect jump as call */
    (**(code **)(*param_1 + 0x48))();
    return;
}

}  // namespace seed_006eb160
