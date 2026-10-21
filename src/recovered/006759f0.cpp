// 0x006759f0: function not yet identified
//
// Body: 49 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: undefined4 FUN_006759f0(int param_1,int *param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_006759f0 {

undefined4 __stdcall FUN_006759f0(int param_1, int *param_2)
{
    if (param_2 == (int *)0x0) {
        return 0x80004003;
    }
    if (*(int *)(param_1 + 0x50) != 0) {
        *param_2 = *(int *)(param_1 + 0x50);
        *(undefined4 *)(param_1 + 0x50) = 0;
        return 0;
    }
    return 1;
}

}  // namespace seed_006759f0
