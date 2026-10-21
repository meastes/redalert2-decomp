// 0x006b47e0: function not yet identified
//
// Body: 36 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: undefined4 __thiscall FUN_006b47e0(int param_1,int param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// Adjusted from the Ghidra seed by permute_seeds.py (signedness, comparison order, return width) to
// match the original; edit freely, this file is no longer regenerated.
#include "shared/ghidra_types.hpp"

namespace seed_006b47e0 {

struct Owner_006b47e0 { bool FUN_006b47e0(int param_2); };

bool Owner_006b47e0::FUN_006b47e0(int param_2)
{
    int param_1 = (int)this;
    if (param_2 != 0) {
        *(undefined4 *)(param_2 + 0xa8) = *(undefined4 *)(param_1 + 0xa0);
        *(int *)(param_1 + 0xa0) = param_2;
        return 1;
    }
    return 0;
}

}  // namespace seed_006b47e0
