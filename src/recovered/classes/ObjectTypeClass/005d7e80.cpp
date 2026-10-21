// 0x005d7e80: function not yet identified
//
// Owner: ObjectTypeClass, virtual slot 7 (vtable +0x1c) (from RTTI/vtables).
// Body: 24 bytes (frozen inventory bound).
// Referenced from 11 sites (data, unconditional call).
// Ghidra prototype: int FUN_005d7e80(undefined4 param_1,undefined4 param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_005d7e80 {

extern undefined4 __stdcall FUN_00410180(int *param_1, int *param_2);

int __stdcall FUN_005d7e80(undefined4 param_1, undefined4 param_2)
{
    int iVar1;

    iVar1 = (int)(FUN_00410180((int *)(param_1), (int *)(param_2)));
    if (iVar1 >= 0) {
        iVar1 = (int)(0);
    }
    return iVar1;
}

}  // namespace seed_005d7e80
