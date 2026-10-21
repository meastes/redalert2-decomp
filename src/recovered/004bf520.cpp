// 0x004bf520: function not yet identified
//
// Body: 33 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: bool FUN_004bf520(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_004bf520 {

bool __stdcall FUN_004bf520(int param_1)
{
    int iVar1;

    iVar1 = (int)((**(code **)(**(int **)(param_1 + 8) + 0x80))());
    return *(char *)(iVar1 + 0xaf2) == '\0';
}

}  // namespace seed_004bf520
