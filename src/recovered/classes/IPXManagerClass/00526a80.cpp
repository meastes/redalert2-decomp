// 0x00526a80: function not yet identified
//
// Owner: IPXManagerClass, virtual slot 20 (vtable +0x50) (from RTTI/vtables).
// Body: 31 bytes (frozen inventory bound).
// Referenced from 5 sites (data, unconditional call).
// Ghidra prototype: undefined4 __fastcall FUN_00526a80(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00526a80 {

undefined4 __fastcall FUN_00526a80(int param_1)
{
    if (((*(char *)(param_1 + 4) != '\0') && (*(char *)(param_1 + 5) != '\0')) &&
          (*(int *)(param_1 + 0x4c) != 0)) {
        return *(undefined4 *)(*(int *)(*(int *)(param_1 + 0x4c) + 4) + 0x28);
    }
    return 0;
}

}  // namespace seed_00526a80
