// 0x00724d60: function not yet identified
//
// Body: 30 bytes (frozen inventory bound).
// Referenced from 11 sites (unconditional call).
// Ghidra prototype: int __thiscall FUN_00724d60(int param_1,int param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00724d60 {

struct Owner_00724d60 { int FUN_00724d60(int param_2); };

int Owner_00724d60::FUN_00724d60(int param_2)
{
    int param_1 = (int)this;
    if ((param_2 >= 0) && (param_2 < *(int *)(param_1 + 0x38))) {
        return *(int *)(param_1 + 0x2c) + param_2 * 0xc;
    }
    return 0;
}

}  // namespace seed_00724d60
