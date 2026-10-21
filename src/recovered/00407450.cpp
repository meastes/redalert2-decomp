// 0x00407450: function not yet identified
//
// Body: 15 bytes (frozen inventory bound).
// Referenced from 8 sites (unconditional call).
// Ghidra prototype: int __fastcall FUN_00407450(int *param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00407450 {

int __fastcall FUN_00407450(int *param_1)
{
    int *piVar1;

    piVar1 = (int *)*param_1;
    if (piVar1 == (int *)0x0) {
        return 0;
    }
    *param_1 = *piVar1;
    return (int)(piVar1 + 2);
}

}  // namespace seed_00407450
