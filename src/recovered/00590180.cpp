// 0x00590180: function not yet identified
//
// Body: 41 bytes (frozen inventory bound).
// Referenced from 13 sites (unconditional call).
// Ghidra prototype: void __thiscall FUN_00590180(float *param_1,float param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00590180 {

struct Owner_00590180 { void FUN_00590180(float param_2); };

void Owner_00590180::FUN_00590180(float param_2)
{
    float * param_1 = (float *)this;
    param_1[3] = param_2 * *param_1 + param_1[3];
    param_1[7] = param_2 * param_1[4] + param_1[7];
    param_1[0xb] = param_2 * param_1[8] + param_1[0xb];
    return;
}

}  // namespace seed_00590180
