// 0x006c12c0: function not yet identified
//
// Owner: TechnoClass, virtual slot 32 (vtable +0x80) (from RTTI/vtables).
// Body: 8 bytes (frozen inventory bound).
// Referenced from 6 sites (data).
// Ghidra prototype: void __fastcall FUN_006c12c0(int *param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_006c12c0 {

void __fastcall FUN_006c12c0(int *param_1)
{
                                        /* WARNING: Could not recover jumptable at 0x006c12c2. Too many branches */
                                        /* WARNING: Treating indirect jump as call */
    (**(code **)(*param_1 + 0x84))();
    return;
}

}  // namespace seed_006c12c0
