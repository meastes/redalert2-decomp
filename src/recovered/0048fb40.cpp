// 0x0048fb40: function not yet identified
//
// Body: 74 bytes (frozen inventory bound).
// Referenced from 4 sites (unconditional call).
// Ghidra prototype: undefined1 __thiscall FUN_0048fb40(int param_1,int *param_2,int param_3)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// Adjusted from the Ghidra seed by permute_seeds.py (signedness, comparison order) to
// match the original; edit freely, this file is no longer regenerated.
#include "shared/ghidra_types.hpp"

namespace seed_0048fb40 {

struct Owner_0048fb40 { undefined1 FUN_0048fb40(int *param_2, int param_3); };

undefined1 Owner_0048fb40::FUN_0048fb40(int *param_2, int param_3)
{
    int param_1 = (int)this;
    undefined1 uVar1;

    uVar1 = (undefined1)(0);
    *param_2 = 0;
    if (param_3 == -1) {
        param_3 = (int)(*(int *)(param_1 + 0x38));
    }
    if ((param_3 < 0) || (param_3 >= *(int *)(param_1 + 0x40))) {
        param_3 = (int)(-1);
    }
    if (*(char *)(param_1 + 0x6c) != '\0') {
        if (param_3 != -1) {
            *param_2 = *(int *)(*(int *)(param_1 + 0x3c) + param_3 * 4);
        }
        if (*param_2 != 0) {
            uVar1 = (undefined1)(1);
        }
    }
    return uVar1;
}

}  // namespace seed_0048fb40
