// 0x006c16d0: function not yet identified
//
// Body: 24 bytes (frozen inventory bound).
// Referenced from 5 sites (data).
// Ghidra prototype: bool __fastcall FUN_006c16d0(int *param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// Adjusted from the Ghidra seed by permute_seeds.py (signedness, comparison order, return width) to
// match the original; edit freely, this file is no longer regenerated.
#include "shared/ghidra_types.hpp"

namespace seed_006c16d0 {

int __fastcall FUN_006c16d0(int *param_1)
{
    int iVar1;

    iVar1 = (int)((**(code **)(*param_1 + 0x80))());
    return *(char *)(iVar1 + 0xad9) != '\0';
}

}  // namespace seed_006c16d0
