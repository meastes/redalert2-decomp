// 0x00622200: function not yet identified
//
// Body: 41 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: void __thiscall FUN_00622200(float *param_1,float param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00622200 {

struct Owner_00622200 { void FUN_00622200(float param_2); };

void Owner_00622200::FUN_00622200(float param_2)
{
    float * param_1 = (float *)this;
    *param_1 = param_2 * *param_1;
    param_1[1] = param_2 * param_1[1];
    param_1[2] = param_2 * param_1[2];
    param_1[3] = param_2 * param_1[3];
    return;
}

}  // namespace seed_00622200
