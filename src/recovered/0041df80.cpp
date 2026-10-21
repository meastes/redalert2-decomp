// 0x0041df80: function not yet identified
//
// Body: 13 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __thiscall FUN_0041df80(int param_1,undefined4 param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_0041df80 {

struct Owner_0041df80 { void FUN_0041df80(undefined4 param_2); };

void Owner_0041df80::FUN_0041df80(undefined4 param_2)
{
    int param_1 = (int)this;
    *(undefined4 *)(param_1 + 0xd8) = param_2;
    return;
}

}  // namespace seed_0041df80
