// 0x004bfb60: function not yet identified
//
// Body: 37 bytes (frozen inventory bound).
// Referenced from 5 sites (unconditional call).
// Ghidra prototype: undefined4 __thiscall FUN_004bfb60(int *param_1,int *param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_004bfb60 {

struct Owner_004bfb60 { undefined4 FUN_004bfb60(int *param_2); };

undefined4 Owner_004bfb60::FUN_004bfb60(int *param_2)
{
    int * param_1 = (int *)this;
    if ((*param_1 == *param_2) && (param_1[1] == param_2[1])) {
        return 1;
    }
    return 0;
}

}  // namespace seed_004bfb60
