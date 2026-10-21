// 0x004cf140: function not yet identified
//
// Owner: GadgetClass, virtual slot 16 (vtable +0x40) (from RTTI/vtables).
// Body: 13 bytes (frozen inventory bound).
// Referenced from 41 sites (data, unconditional call).
// Ghidra prototype: void __fastcall FUN_004cf140(int *param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_004cf140 {

void __fastcall FUN_004cf140(int *param_1)
{
    *(undefined1 *)((int)param_1 + 0x1e) = 0;
    *(undefined1 *)(param_1 + 7) = 1;
                                        /* WARNING: Could not recover jumptable at 0x004cf14a. Too many branches */
                                        /* WARNING: Treating indirect jump as call */
    (**(code **)(*param_1 + 0x54))();
    return;
}

}  // namespace seed_004cf140
