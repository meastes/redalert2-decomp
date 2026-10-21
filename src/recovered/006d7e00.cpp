// 0x006d7e00: function not yet identified
//
// Body: 18 bytes (frozen inventory bound).
// Referenced from 5 sites (data).
// Ghidra prototype: void __fastcall FUN_006d7e00(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_006d7e00 {

void __fastcall FUN_006d7e00(int param_1)
{
    if (0 < *(int *)(param_1 + 0x254)) {
        *(int *)(param_1 + 0x254) = *(int *)(param_1 + 0x254) + -1;
    }
    return;
}

}  // namespace seed_006d7e00
