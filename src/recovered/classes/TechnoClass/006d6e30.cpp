// 0x006d6e30: function not yet identified
//
// Owner: TechnoClass, virtual slot 114 (vtable +0x1c8) (from RTTI/vtables).
// Body: 26 bytes (frozen inventory bound).
// Referenced from 6 sites (data).
// Ghidra prototype: undefined1 __fastcall FUN_006d6e30(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_006d6e30 {

undefined1 __fastcall FUN_006d6e30(int param_1)
{
    if ((*(char *)(param_1 + 0x204) == '\0') && (*(char *)(param_1 + 0x205) == '\0')) {
        return 1;
    }
    return 0;
}

}  // namespace seed_006d6e30
