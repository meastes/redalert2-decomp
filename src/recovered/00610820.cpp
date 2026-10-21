// 0x00610820: function not yet identified
//
// Body: 10 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __thiscall FUN_00610820(int param_1,undefined4 param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00610820 {

struct Owner_00610820 { void FUN_00610820(undefined4 param_2); };

void Owner_00610820::FUN_00610820(undefined4 param_2)
{
    int param_1 = (int)this;
    *(undefined4 *)(param_1 + 8) = param_2;
    return;
}

}  // namespace seed_00610820
