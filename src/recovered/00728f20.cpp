// 0x00728f20: function not yet identified
//
// Body: 31 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: undefined4 __thiscall FUN_00728f20(int param_1,uint param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00728f20 {

struct Owner_00728f20 { undefined4 FUN_00728f20(uint param_2); };

undefined4 Owner_00728f20::FUN_00728f20(uint param_2)
{
    int param_1 = (int)this;
    if ((*(int *)(param_1 + 0xc) != 0) && (param_2 < *(uint *)(*(int *)(param_1 + 0xc) + 0x24))) {
        return 1;
    }
    return 0;
}

}  // namespace seed_00728f20
