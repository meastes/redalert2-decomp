// 0x005ac830: function not yet identified
//
// Body: 25 bytes (frozen inventory bound).
// Referenced from 2 sites (unconditional call).
// Ghidra prototype: void __thiscall FUN_005ac830(int param_1,uint param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// Adjusted from the Ghidra seed by permute_seeds.py (signedness, comparison order) to
// match the original; edit freely, this file is no longer regenerated.
#include "shared/ghidra_types.hpp"

namespace seed_005ac830 {

struct Owner_005ac830 { void FUN_005ac830(uint param_2); };

void Owner_005ac830::FUN_005ac830(uint param_2)
{
    int param_1 = (int)this;
    uint uVar1;

    *(uint *)(param_1 + 0x30) = param_2;
    uVar1 = (uint)*(short *)(*(int *)(param_1 + 0x1c) + 6);
    if (param_2 >= uVar1) {
        *(uint *)(param_1 + 0x30) = uVar1 - 1;
    }
    return;
}

}  // namespace seed_005ac830
