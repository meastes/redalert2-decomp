// 0x006ed900: function not yet identified
//
// Owner: TriggerClass, virtual slot 10 (vtable +0x28) (from RTTI/vtables).
// Body: 34 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: void __thiscall FUN_006ed900(int param_1,int param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_006ed900 {

struct Owner_006ed900 { void FUN_006ed900(int param_2, int unused_1); };

void Owner_006ed900::FUN_006ed900(int param_2, int unused_1)
{
    int param_1 = (int)this;
    if (*(int *)(param_1 + 0x24) == param_2) {
        *(undefined4 *)(param_1 + 0x24) = 0;
    }
    if (*(int *)(param_1 + 0x28) == param_2) {
        *(undefined4 *)(param_1 + 0x28) = *(undefined4 *)(*(int *)(param_1 + 0x28) + 0x28);
    }
    return;
}

}  // namespace seed_006ed900
