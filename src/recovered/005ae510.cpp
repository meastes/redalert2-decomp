// 0x005ae510: function not yet identified
//
// Body: 10 bytes (frozen inventory bound).
// Referenced from 4 sites (unconditional call).
// Ghidra prototype: void __thiscall FUN_005ae510(int param_1,undefined1 param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_005ae510 {

struct Owner_005ae510 { void FUN_005ae510(undefined1 param_2); };

void Owner_005ae510::FUN_005ae510(undefined1 param_2)
{
    int param_1 = (int)this;
    *(undefined1 *)(param_1 + 0x30) = param_2;
    return;
}

}  // namespace seed_005ae510
