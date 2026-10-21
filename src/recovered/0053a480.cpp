// 0x0053a480: function not yet identified
//
// Body: 30 bytes (frozen inventory bound).
// Referenced from 12 sites (data, unconditional call).
// Ghidra prototype: undefined4 __thiscall FUN_0053a480(int param_1,int param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// Adjusted from the Ghidra seed by permute_seeds.py (signedness, comparison order) to
// match the original; edit freely, this file is no longer regenerated.
#include "shared/ghidra_types.hpp"

namespace seed_0053a480 {

struct Owner_0053a480 { undefined4 FUN_0053a480(int param_2); };

undefined4 Owner_0053a480::FUN_0053a480(int param_2)
{
    int param_1 = (int)this;
    int iVar1;

    if (*(int *)(param_1 + 0x44) == 0) {
        return 0;
    }
    iVar1 = (int)(*(int *)(param_1 + 0x44) + -1);
    if (param_2 >= iVar1) {
        param_2 = (int)(iVar1);
    }
    return *(undefined4 *)(*(int *)(param_1 + 0x38) + param_2 * 4);
}

}  // namespace seed_0053a480
