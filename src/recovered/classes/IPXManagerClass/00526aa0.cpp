// 0x00526aa0: function not yet identified
//
// Owner: IPXManagerClass, virtual slot 21 (vtable +0x54) (from RTTI/vtables).
// Body: 31 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: undefined4 __fastcall FUN_00526aa0(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00526aa0 {

undefined4 __fastcall FUN_00526aa0(int param_1)
{
    if (((*(char *)(param_1 + 4) != '\0') && (*(char *)(param_1 + 5) != '\0')) &&
          (*(int *)(param_1 + 0x4c) != 0)) {
        return *(undefined4 *)(*(int *)(*(int *)(param_1 + 0x4c) + 4) + 0x38);
    }
    return 0;
}

}  // namespace seed_00526aa0
