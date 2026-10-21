// 0x0054faf0: function not yet identified
//
// Body: 35 bytes (frozen inventory bound).
// Referenced from 13 sites (unconditional call).
// Ghidra prototype: int __thiscall FUN_0054faf0(int param_1,short *param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_0054faf0 {

struct Owner_0054faf0 { int FUN_0054faf0(short *param_2); };

int Owner_0054faf0::FUN_0054faf0(short *param_2)
{
    int param_1 = (int)this;
    return (*(int *)(param_1 + 0xf4) + 1 + *(int *)(param_1 + 0xf0)) * (int)param_2[1] + (int)*param_2
    ;
}

}  // namespace seed_0054faf0
