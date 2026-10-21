// 0x00492160: function not yet identified
//
// Body: 29 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: undefined4 __fastcall FUN_00492160(int *param_1,int *param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00492160 {

undefined4 __fastcall FUN_00492160(int *param_1, int *param_2)
{
    if ((param_1[1] == param_2[1]) && (*param_1 == *param_2)) {
        return 1;
    }
    return 0;
}

}  // namespace seed_00492160
