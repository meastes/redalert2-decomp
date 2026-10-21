// 0x00668910: function not yet identified
//
// Body: 12 bytes (frozen inventory bound).
// Referenced from 2 sites (unconditional call).
// Ghidra prototype: undefined4 __thiscall FUN_00668910(int param_1,undefined4 param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// Adjusted from the Ghidra seed by permute_seeds.py (signedness, comparison order, return width) to
// match the original; edit freely, this file is no longer regenerated.
#include "shared/ghidra_types.hpp"

namespace seed_00668910 {

struct Owner_00668910 { bool FUN_00668910(undefined4 param_2); };

bool Owner_00668910::FUN_00668910(undefined4 param_2)
{
    int param_1 = (int)this;
    *(undefined4 *)(param_1 + 0x2c) = param_2;
    return 1;
}

}  // namespace seed_00668910
