// 0x0041c1f0: function not yet identified
//
// Owner: AircraftTypeClass, virtual slot 6 (vtable +0x18) (from RTTI/vtables).
// Body: 29 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: int FUN_0041c1f0(undefined4 param_1,undefined4 param_2,undefined4 param_3)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_0041c1f0 {

extern undefined4 __stdcall FUN_006dec10(int param_1, int *param_2, undefined4 param_3);

int __stdcall FUN_0041c1f0(undefined4 param_1, undefined4 param_2, undefined4 param_3)
{
    int iVar1;

    iVar1 = (int)(FUN_006dec10((int)(param_1), (int *)(param_2), (undefined4)(param_3)));
    if (iVar1 >= 0) {
        iVar1 = (int)(0);
    }
    return iVar1;
}

}  // namespace seed_0041c1f0
