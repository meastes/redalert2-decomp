// 0x00526a40: function not yet identified
//
// Owner: IPXManagerClass, virtual slot 7 (vtable +0x1c) (from RTTI/vtables).
// Body: 27 bytes (frozen inventory bound).
// Referenced from 34 sites (data, unconditional call).
// Ghidra prototype: undefined4 __fastcall FUN_00526a40(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00526a40 {

undefined4 __fastcall FUN_00526a40(int param_1)
{
    if ((*(char *)(param_1 + 4) != '\0') && (*(char *)(param_1 + 5) != '\0')) {
        return *(undefined4 *)(*(int *)(*(int *)(param_1 + 0x48) + 4) + 0x28);
    }
    return 0;
}

}  // namespace seed_00526a40
