// 0x00692830: function not yet identified
//
// Body: 33 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: undefined4 FUN_00692830(int param_1,int param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00692830 {

undefined4 __stdcall FUN_00692830(int param_1, int param_2)
{
    if (param_2 != 0) {
        *(int *)(param_1 + 4) = *(int *)(param_1 + 4) + 1;
        return 0;
    }
    *(int *)(param_1 + 4) = *(int *)(param_1 + 4) + -1;
    return 0;
}

}  // namespace seed_00692830
