// 0x0048e6b0: function not yet identified
//
// Body: 26 bytes (frozen inventory bound).
// Referenced from 10 sites (unconditional call).
// Ghidra prototype: undefined4 __thiscall FUN_0048e6b0(int param_1,undefined4 *param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// Adjusted from the Ghidra seed by permute_seeds.py (signedness, comparison order, return width) to
// match the original; edit freely, this file is no longer regenerated.
#include "shared/ghidra_types.hpp"

namespace seed_0048e6b0 {

struct Owner_0048e6b0 { bool FUN_0048e6b0(undefined4 *param_2); };

bool Owner_0048e6b0::FUN_0048e6b0(undefined4 *param_2)
{
    int param_1 = (int)this;
    if (*(char *)(param_1 + 0x6c) == '\0') {
        return 0;
    }
    *param_2 = *(undefined4 *)(param_1 + 0x44);
    return 1;
}

}  // namespace seed_0048e6b0
