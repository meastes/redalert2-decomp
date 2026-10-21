// 0x005254c0: function not yet identified
//
// Owner: IPXManagerClass, virtual slot 18 (vtable +0x48) (from RTTI/vtables).
// Body: 63 bytes (frozen inventory bound).
// Referenced from 3 sites (data, unconditional call).
// Ghidra prototype: void __thiscall FUN_005254c0(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_005254c0 {

struct Owner_005254c0 { void FUN_005254c0(undefined4 param_2, undefined4 param_3, undefined4 param_4); };

void Owner_005254c0::FUN_005254c0(undefined4 param_2, undefined4 param_3, undefined4 param_4)
{
    int param_1 = (int)this;
    if (*(int *)(param_1 + 0x4c) != 0) {
        *(undefined4 *)(*(int *)(param_1 + 0x4c) + 0x28) = param_2;
        *(undefined4 *)(*(int *)(param_1 + 0x4c) + 0x2c) = param_3;
        *(undefined4 *)(*(int *)(param_1 + 0x4c) + 0x30) = param_4;
    }
    if (*(int *)(param_1 + 0x50) != 0) {
        *(undefined4 *)(*(int *)(param_1 + 0x50) + 0x28) = param_2;
        *(undefined4 *)(*(int *)(param_1 + 0x50) + 0x2c) = param_3;
        *(undefined4 *)(*(int *)(param_1 + 0x50) + 0x30) = param_4;
    }
    return;
}

}  // namespace seed_005254c0
