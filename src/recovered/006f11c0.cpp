// 0x006f11c0: function not yet identified
//
// Body: 49 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: undefined4 FUN_006f11c0(int param_1)
// Callees with accepted source:
//   FUN_0053d4b0 -> src/recovered/0053d4b0.cpp
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_006f11c0 {

extern undefined4 __stdcall FUN_0053d4b0(int);

undefined4 __stdcall FUN_006f11c0(int param_1)
{
    int iVar1;
    undefined4 uVar2;

    iVar1 = (int)(*(int *)(param_1 + 0x14));
    if ((((iVar1 != 3) && (iVar1 != 2)) && (iVar1 != 7)) && ((iVar1 != 6 && (iVar1 != 5)))) {
        uVar2 = (undefined4)(FUN_0053d4b0((int)(param_1)));
        return uVar2;
    }
    return 2;
}

}  // namespace seed_006f11c0
