// 0x005902d0: function not yet identified
//
// Body: 31 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: void __thiscall FUN_005902d0(float *param_1,float param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_005902d0 {

struct Owner_005902d0 { void FUN_005902d0(float param_2); };

void Owner_005902d0::FUN_005902d0(float param_2)
{
    float * param_1 = (float *)this;
    *param_1 = param_2 * *param_1;
    param_1[4] = param_2 * param_1[4];
    param_1[8] = param_2 * param_1[8];
    return;
}

}  // namespace seed_005902d0
