// 0x004fc880: function not yet identified
//
// Body: 75 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: undefined4 FUN_004fc880(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_004fc880 {

extern "C" undefined4 DAT_00a41080;
extern "C" undefined4 DAT_00a41084;
extern "C" undefined4 DAT_00a41088;

undefined4 __stdcall FUN_004fc880(int param_1)
{
    if ((((*(int *)(param_1 + 0x14) == DAT_00a41080) && (*(int *)(param_1 + 0x18) == DAT_00a41084)) &&
            (*(int *)(param_1 + 0x1c) == DAT_00a41088)) &&
          (((*(int *)(param_1 + 0x20) == DAT_00a41080 && (*(int *)(param_1 + 0x24) == DAT_00a41084)) &&
            (*(int *)(param_1 + 0x28) == DAT_00a41088)))) {
        return 0;
    }
    return 1;
}

}  // namespace seed_004fc880
