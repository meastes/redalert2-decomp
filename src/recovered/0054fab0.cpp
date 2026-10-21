// 0x0054fab0: function not yet identified
//
// Body: 54 bytes (frozen inventory bound).
// Referenced from 22 sites (unconditional call).
// Ghidra prototype: int __thiscall FUN_0054fab0(int param_1,short *param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// Adjusted from the Ghidra seed by permute_seeds.py (signedness, comparison order) to
// match the original; edit freely, this file is no longer regenerated.
#include "shared/ghidra_types.hpp"

namespace seed_0054fab0 {

struct Owner_0054fab0 { int FUN_0054fab0(short *param_2); };

int Owner_0054fab0::FUN_0054fab0(short *param_2)
{
    int param_1 = (int)this;
    int iVar1;

    iVar1 = (*(int *)(param_1 + 0xf4) + 1 + *(int *)(param_1 + 0xf0)) * (int)param_2[1] +
                    (int)*param_2;
    if (iVar1 < 0) {
        return 0;
    }
    if (iVar1 >= *(int *)(param_1 + 0x68)) {
        iVar1 = (int)(*(int *)(param_1 + 0x68) + -1);
    }
    return iVar1;
}

}  // namespace seed_0054fab0
