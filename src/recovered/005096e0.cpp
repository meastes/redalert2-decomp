// 0x005096e0: function not yet identified
//
// Body: 44 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: undefined4 FUN_005096e0(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// Adjusted from the Ghidra seed by permute_seeds.py (signedness, comparison order, return width) to
// match the original; edit freely, this file is no longer regenerated.
#include "shared/ghidra_types.hpp"

namespace seed_005096e0 {

bool __stdcall FUN_005096e0(int param_1)
{
    if ((((param_1 != 9) && (param_1 != 10)) && (param_1 != 0x12)) &&
          (((param_1 != 0x13 && (param_1 != 0x17)) && (param_1 != 0x20)))) {
        return 0;
    }
    return 1;
}

}  // namespace seed_005096e0
