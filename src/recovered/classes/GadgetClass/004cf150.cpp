// 0x004cf150: function not yet identified
//
// Owner: GadgetClass, virtual slot 15 (vtable +0x3c) (from RTTI/vtables).
// Body: 13 bytes (frozen inventory bound).
// Referenced from 40 sites (data, unconditional call).
// Ghidra prototype: void __fastcall FUN_004cf150(int *param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_004cf150 {

void __fastcall FUN_004cf150(int *param_1)
{
    *(undefined1 *)((int)param_1 + 0x1e) = 1;
    *(undefined1 *)(param_1 + 7) = 1;
                                        /* WARNING: Could not recover jumptable at 0x004cf15a. Too many branches */
                                        /* WARNING: Treating indirect jump as call */
    (**(code **)(*param_1 + 0x54))();
    return;
}

}  // namespace seed_004cf150
