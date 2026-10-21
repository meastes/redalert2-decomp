// 0x00590090: function not yet identified
//
// Body: 95 bytes (frozen inventory bound).
// Referenced from 4 sites (unconditional call).
// Ghidra prototype: void __thiscall FUN_00590090(float *param_1,float param_2,float param_3,float param_4)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00590090 {

struct Owner_00590090 { void FUN_00590090(float param_2, float param_3, float param_4); };

void Owner_00590090::FUN_00590090(float param_2, float param_3, float param_4)
{
    float * param_1 = (float *)this;
    param_1[3] = param_2 * *param_1 + param_4 * param_1[2] + param_3 * param_1[1] + param_1[3];
    param_1[7] = param_4 * param_1[6] + param_3 * param_1[5] + param_2 * param_1[4] + param_1[7];
    param_1[0xb] = param_4 * param_1[10] + param_3 * param_1[9] + param_2 * param_1[8] + param_1[0xb];
    return;
}

}  // namespace seed_00590090
