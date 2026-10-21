// 0x005903a0: function not yet identified
//
// Body: 68 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __thiscall FUN_005903a0(float *param_1,float param_2,float param_3)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_005903a0 {

struct Owner_005903a0 { void FUN_005903a0(float param_2, float param_3); };

void Owner_005903a0::FUN_005903a0(float param_2, float param_3)
{
    float * param_1 = (float *)this;
    param_1[2] = param_2 * *param_1 + param_3 * param_1[1] + param_1[2];
    param_1[6] = param_3 * param_1[5] + param_2 * param_1[4] + param_1[6];
    param_1[10] = param_3 * param_1[9] + param_2 * param_1[8] + param_1[10];
    return;
}

}  // namespace seed_005903a0
