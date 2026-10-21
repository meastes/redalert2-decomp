// 0x0070ed10: function not yet identified
//
// Owner: VoxelAnimTypeClass, virtual slot 10 (vtable +0x28) (from RTTI/vtables).
// Body: 99 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: void __thiscall FUN_0070ed10(int param_1,int param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_0070ed10 {

struct Owner_0070ed10 { void FUN_0070ed10(int param_2, int unused_1); };

void Owner_0070ed10::FUN_0070ed10(int param_2, int unused_1)
{
    int param_1 = (int)this;
    if (*(int *)(param_1 + 0x2c8) == param_2) {
        *(undefined4 *)(param_1 + 0x2c8) = 0;
    }
    if (*(int *)(param_1 + 0x2b4) == param_2) {
        *(undefined4 *)(param_1 + 0x2b4) = 0;
    }
    if (*(int *)(param_1 + 0x2b8) == param_2) {
        *(undefined4 *)(param_1 + 0x2b8) = 0;
    }
    if (*(int *)(param_1 + 700) == param_2) {
        *(undefined4 *)(param_1 + 700) = 0;
    }
    if (*(int *)(param_1 + 0x2a4) == param_2) {
        *(undefined4 *)(param_1 + 0x2a4) = 0;
    }
    if (*(int *)(param_1 + 0x2cc) == param_2) {
        *(undefined4 *)(param_1 + 0x2cc) = 0;
    }
    return;
}

}  // namespace seed_0070ed10
