// 0x006383c0: function not yet identified
//
// Owner: RAMFileClass, virtual slot 4 (vtable +0x10) (from RTTI/vtables).
// Body: 30 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: undefined4 __fastcall FUN_006383c0(int *param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_006383c0 {

undefined4 __fastcall FUN_006383c0(int *param_1)
{
    char cVar1;

    cVar1 = (char)((**(code **)(*param_1 + 0x18))());
    if (cVar1 == '\0') {
        param_1[3] = 0;
        return 1;
    }
    return 0;
}

}  // namespace seed_006383c0
