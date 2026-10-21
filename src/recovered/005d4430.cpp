// 0x005d4430: function not yet identified
//
// Body: 49 bytes (frozen inventory bound).
// Referenced from 12 sites (unconditional call).
// Ghidra prototype: undefined4 __thiscall FUN_005d4430(int param_1,int param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// Adjusted from the Ghidra seed by permute_seeds.py (signedness, comparison order, return width) to
// match the original; edit freely, this file is no longer regenerated.
#include "shared/ghidra_types.hpp"

namespace seed_005d4430 {

struct Owner_005d4430 { bool FUN_005d4430(int param_2); };

bool Owner_005d4430::FUN_005d4430(int param_2)
{
    int param_1 = (int)this;
    int iVar1;

    iVar1 = (int)(*(int *)(param_1 + 0x34));
    if (iVar1 != 0) {
        *(int *)(iVar1 + 0x2c) = *(int *)(iVar1 + 0x2c) + -1;
        *(undefined4 *)(param_1 + 0x34) = 0;
    }
    if (param_2 != 0) {
        *(int *)(param_1 + 0x34) = param_2;
        *(int *)(param_2 + 0x2c) = *(int *)(param_2 + 0x2c) + 1;
        return 1;
    }
    return 0;
}

}  // namespace seed_005d4430
