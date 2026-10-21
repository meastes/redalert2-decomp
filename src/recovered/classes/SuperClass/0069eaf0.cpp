// 0x0069eaf0: function not yet identified
//
// Owner: SuperClass, virtual slot 10 (vtable +0x28) (from RTTI/vtables).
// Body: 43 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: void __thiscall FUN_0069eaf0(int param_1,int param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_0069eaf0 {

struct Owner_0069eaf0 { void FUN_0069eaf0(int param_2, int unused_1); };

void Owner_0069eaf0::FUN_0069eaf0(int param_2, int unused_1)
{
    int param_1 = (int)this;
    if (param_2 == *(int *)(param_1 + 0x28)) {
        *(undefined4 *)(param_1 + 0x28) = 0;
    }
    if (param_2 == *(int *)(param_1 + 0x24)) {
        *(undefined4 *)(param_1 + 0x24) = 0;
    }
    if (param_2 == *(int *)(param_1 + 0x50)) {
        *(undefined4 *)(param_1 + 0x50) = 0;
        *(undefined1 *)(param_1 + 0x54) = 1;
    }
    return;
}

}  // namespace seed_0069eaf0
