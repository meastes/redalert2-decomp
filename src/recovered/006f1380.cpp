// 0x006f1380: function not yet identified
//
// Body: 30 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: undefined4 FUN_006f1380(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_006f1380 {

undefined4 __stdcall FUN_006f1380(int param_1)
{
    if ((*(int *)(param_1 + 0x14) != 5) && (*(int *)(param_1 + 0x14) != 6)) {
        return 0;
    }
    return 1;
}

}  // namespace seed_006f1380
