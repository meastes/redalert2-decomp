// 0x0041b040: function not yet identified
//
// Owner: AircraftClass, virtual slot 31 (vtable +0x7c) (from RTTI/vtables).
// Body: 5 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: void __fastcall FUN_0041b040(int *param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_0041b040 {

void __fastcall FUN_0041b040(int *param_1)
{
                                        /* WARNING: Could not recover jumptable at 0x0041b042. Too many branches */
                                        /* WARNING: Treating indirect jump as call */
    (**(code **)(*param_1 + 0x50))();
    return;
}

}  // namespace seed_0041b040
