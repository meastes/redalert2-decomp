// 0x006d6a80: function not yet identified
//
// Owner: TechnoClass, virtual slot 6 (vtable +0x18) (from RTTI/vtables).
// Body: 25 bytes (frozen inventory bound).
// Referenced from 3 sites (data, unconditional call).
// Ghidra prototype: undefined4 FUN_006d6a80(undefined4 param_1,undefined4 param_2,undefined4 param_3)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_006d6a80 {

extern undefined4 __stdcall FUN_00636d20(int param_1, int *param_2, undefined4 param_3);

undefined4 __stdcall FUN_006d6a80(undefined4 param_1, undefined4 param_2, undefined4 param_3)
{
    FUN_00636d20((int)(param_1), (int *)(param_2), (undefined4)(param_3));
    return 0;
}

}  // namespace seed_006d6a80
