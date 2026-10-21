// 0x007730f0: function not yet identified
//
// Owner: WWMouseClass, virtual slot 9 (vtable +0x24) (from RTTI/vtables).
// Body: 5 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: void __fastcall FUN_007730f0(int *param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_007730f0 {

void __fastcall FUN_007730f0(int *param_1)
{
                                        /* WARNING: Could not recover jumptable at 0x007730f2. Too many branches */
                                        /* WARNING: Treating indirect jump as call */
    (**(code **)(*param_1 + 0x10))();
    return;
}

}  // namespace seed_007730f0
