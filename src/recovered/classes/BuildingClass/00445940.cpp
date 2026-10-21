// 0x00445940: function not yet identified
//
// Owner: BuildingClass, virtual slot 130 (vtable +0x208) (from RTTI/vtables).
// Body: 8 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: void __fastcall FUN_00445940(int *param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00445940 {

void __fastcall FUN_00445940(int *param_1)
{
                                        /* WARNING: Could not recover jumptable at 0x00445942. Too many branches */
                                        /* WARNING: Treating indirect jump as call */
    (**(code **)(*param_1 + 0x204))();
    return;
}

}  // namespace seed_00445940
