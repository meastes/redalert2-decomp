// 0x005b0950: function not yet identified
//
// Body: 30 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: undefined4 __thiscall FUN_005b0950(int param_1,uint param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_005b0950 {

struct Owner_005b0950 { undefined4 FUN_005b0950(uint param_2); };

undefined4 Owner_005b0950::FUN_005b0950(uint param_2)
{
    int param_1 = (int)this;
    if (*(int *)(param_1 + 0x10) <= (int)(param_2 & 0xffff)) {
        return 0;
    }
    return *(undefined4 *)(*(int *)(param_1 + 4) + (param_2 & 0xffff) * 4);
}

}  // namespace seed_005b0950
