// 0x006108c0: function not yet identified
//
// Body: 10 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __thiscall FUN_006108c0(int param_1,undefined4 param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_006108c0 {

struct Owner_006108c0 { void FUN_006108c0(undefined4 param_2); };

void Owner_006108c0::FUN_006108c0(undefined4 param_2)
{
    int param_1 = (int)this;
    *(undefined4 *)(param_1 + 0x70) = param_2;
    return;
}

}  // namespace seed_006108c0
