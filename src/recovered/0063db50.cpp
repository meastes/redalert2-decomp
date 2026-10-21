// 0x0063db50: function not yet identified
//
// Body: 56 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: undefined4 FUN_0063db50(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_0063db50 {

extern "C" undefined4 DAT_00ab6888;
extern "C" undefined4 DAT_00ab688c;
extern "C" undefined4 DAT_00ab6890;

undefined4 __stdcall FUN_0063db50(int param_1)
{
    if (((*(int *)(param_1 + 0x14) == DAT_00ab6888) && (*(int *)(param_1 + 0x18) == DAT_00ab688c)) &&
          (*(int *)(param_1 + 0x1c) == DAT_00ab6890)) {
        return 0;
    }
    return 1;
}

}  // namespace seed_0063db50
