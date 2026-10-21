// 0x0042f700: function not yet identified
//
// Owner: BufferIOFileClass, virtual slot 6 (vtable +0x18) (from RTTI/vtables).
// Body: 29 bytes (frozen inventory bound).
// Referenced from 3 sites (data, unconditional call).
// Ghidra prototype: bool __fastcall FUN_0042f700(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_0042f700 {

bool __fastcall FUN_0042f700(int param_1)
{
    if ((*(char *)(param_1 + 0x21) != '\0') && (*(char *)(param_1 + 0x25) != '\0')) {
        return true;
    }
    return *(int *)(param_1 + 0x10) != -1;
}

}  // namespace seed_0042f700
