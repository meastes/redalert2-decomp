// 0x005ac810: function not yet identified
//
// Body: 25 bytes (frozen inventory bound).
// Referenced from 2 sites (unconditional call).
// Ghidra prototype: void __thiscall FUN_005ac810(int param_1,uint param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// Adjusted from the Ghidra seed by permute_seeds.py (signedness, comparison order) to
// match the original; edit freely, this file is no longer regenerated.
#include "shared/ghidra_types.hpp"

namespace seed_005ac810 {

struct Owner_005ac810 { void FUN_005ac810(uint param_2); };

void Owner_005ac810::FUN_005ac810(uint param_2)
{
    int param_1 = (int)this;
    uint uVar1;

    *(uint *)(param_1 + 0x2c) = param_2;
    uVar1 = (uint)*(short *)(*(int *)(param_1 + 0x1c) + 6);
    if (param_2 >= uVar1) {
        *(uint *)(param_1 + 0x2c) = uVar1 - 1;
    }
    return;
}

}  // namespace seed_005ac810
