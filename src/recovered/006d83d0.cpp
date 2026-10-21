// 0x006d83d0: function not yet identified
//
// Body: 15 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: undefined1 __fastcall FUN_006d83d0(int *param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_006d83d0 {

undefined1 __fastcall FUN_006d83d0(int *param_1)
{
    int iVar1;

    iVar1 = (int)((**(code **)(*param_1 + 0x80))());
    return *(undefined1 *)(iVar1 + 0x702);
}

}  // namespace seed_006d83d0
