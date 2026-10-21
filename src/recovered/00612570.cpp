// 0x00612570: function not yet identified
//
// Body: 81 bytes (frozen inventory bound).
// Referenced from 13 sites (unconditional call).
// Ghidra prototype: void __fastcall FUN_00612570(int *param_1,int param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// Adjusted from the Ghidra seed by permute_seeds.py (signedness, comparison order) to
// match the original; edit freely, this file is no longer regenerated.
#include "shared/ghidra_types.hpp"

namespace seed_00612570 {

void __fastcall FUN_00612570(int *param_1, int param_2)
{
    int iVar1;

    iVar1 = (int)(param_2 * 2);
    if ((iVar1 < 0) && ((iVar1 >= param_1[2] || (iVar1 >= param_1[3])))) {
        *param_1 = 0;
        param_1[1] = 0;
        param_1[2] = 0;
        param_1[3] = 0;
        return;
    }
    *param_1 = *param_1 - param_2;
    param_1[1] = param_1[1] - param_2;
    param_1[2] = param_1[2] + iVar1;
    param_1[3] = param_1[3] + iVar1;
    return;
}

}  // namespace seed_00612570
