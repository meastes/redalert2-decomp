// 0x0045ec50: function not yet identified
//
// Body: 49 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: undefined4 __fastcall FUN_0045ec50(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_0045ec50 {

undefined4 __fastcall FUN_0045ec50(int param_1)
{
    if ((((*(char *)(param_1 + 0x1362) == '\0') && (*(char *)(param_1 + 0x135e) == '\0')) &&
            (*(char *)(param_1 + 0x1363) == '\0')) && (*(char *)(param_1 + 0x1364) == '\0')) {
        return 0;
    }
    return 1;
}

}  // namespace seed_0045ec50
