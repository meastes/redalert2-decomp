// 0x004bf470: function not yet identified
//
// Body: 34 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: int FUN_004bf470(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_004bf470 {

int __stdcall FUN_004bf470(int param_1)
{
    int iVar1;

    iVar1 = (int)((**(code **)(**(int **)(param_1 + 8) + 0x1b0))());
    return ((0 < iVar1) - 1 & 0xfffffffe) + 4;
}

}  // namespace seed_004bf470
