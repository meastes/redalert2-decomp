// 0x004072b0: function not yet identified
//
// Body: 35 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __fastcall FUN_004072b0(int *param_1,int param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_004072b0 {

void __fastcall FUN_004072b0(int *param_1, int param_2)
{
    int *piVar1;
    int *piVar2;
    int *piVar3;

    piVar1 = (int *)*param_1;
    piVar2 = (int *)param_1[1];
    if (piVar1 != param_1) {
        piVar3 = (int *)(*(int **)(param_2 + 4));
        *piVar3 = (int)piVar1;
        piVar1[1] = (int)piVar3;
        *piVar2 = param_2;
        *(int **)(param_2 + 4) = piVar2;
        *param_1 = (int)param_1;
        param_1[1] = (int)param_1;
        param_1[2] = (int)param_1;
    }
    return;
}

}  // namespace seed_004072b0
