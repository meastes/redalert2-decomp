// 0x0052fbe0: function not yet identified
//
// Owner: JumpjetLocomotionClass, virtual slot 5 (vtable +0x14) (from RTTI/vtables).
// Body: 41 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: void FUN_0052fbe0(undefined4 *param_1,undefined4 param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_0052fbe0 {

extern undefined4 __stdcall FUN_0053d3c0(undefined4 param_1, int *param_2);
extern "C" void* PTR_FUN_007a52a4;
extern "C" void* PTR_FUN_007a536c;

void __stdcall FUN_0052fbe0(undefined4 *param_1, undefined4 param_2)
{
    int iVar1;

    iVar1 = (int)(FUN_0053d3c0((undefined4)(param_1), (int *)(param_2)));
    if ((iVar1 >= 0) && (param_1 != (undefined4 *)0x0)) {
        *param_1 = (undefined4)(&PTR_FUN_007a536c);
        param_1[1] = (undefined4)(&PTR_FUN_007a52a4);
    }
    return;
}

}  // namespace seed_0052fbe0
