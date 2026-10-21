// 0x0048fbc0: function not yet identified
//
// Body: 35 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: undefined4 __thiscall FUN_0048fbc0(int param_1,undefined4 *param_2,undefined4 *param_3)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// Adjusted from the Ghidra seed by permute_seeds.py (signedness, comparison order, return width) to
// match the original; edit freely, this file is no longer regenerated.
#include "shared/ghidra_types.hpp"

namespace seed_0048fbc0 {

struct Owner_0048fbc0 { bool FUN_0048fbc0(undefined4 *param_2, undefined4 *param_3); };

bool Owner_0048fbc0::FUN_0048fbc0(undefined4 *param_2, undefined4 *param_3)
{
    int param_1 = (int)this;
    if (*(char *)(param_1 + 0x6c) != '\0') {
        *param_2 = *(undefined4 *)(param_1 + 0x30);
        *param_3 = *(undefined4 *)(param_1 + 0x34);
        return 1;
    }
    return 0;
}

}  // namespace seed_0048fbc0
