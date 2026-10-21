// 0x006ad600: function not yet identified
//
// Owner: TActionClass, virtual slot 10 (vtable +0x28) (from RTTI/vtables).
// Body: 52 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: void __thiscall FUN_006ad600(int param_1,int param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_006ad600 {

struct Owner_006ad600 { void FUN_006ad600(int param_2, int unused_1); };

void Owner_006ad600::FUN_006ad600(int param_2, int unused_1)
{
    int param_1 = (int)this;
    if (*(int *)(param_1 + 0x28) == param_2) {
        *(undefined4 *)(param_1 + 0x28) = *(undefined4 *)(*(int *)(param_1 + 0x28) + 0x28);
    }
    if (*(int *)(param_1 + 0x30) == param_2) {
        *(undefined4 *)(param_1 + 0x30) = 0;
    }
    if (*(int *)(param_1 + 0x50) == param_2) {
        *(undefined4 *)(param_1 + 0x50) = 0;
    }
    if (*(int *)(param_1 + 0x4c) == param_2) {
        *(undefined4 *)(param_1 + 0x4c) = 0;
    }
    return;
}

}  // namespace seed_006ad600
