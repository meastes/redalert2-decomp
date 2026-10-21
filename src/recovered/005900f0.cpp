// 0x005900f0: function not yet identified
//
// Body: 129 bytes (frozen inventory bound).
// Referenced from 10 sites (unconditional call).
// Ghidra prototype: void __thiscall FUN_005900f0(float *param_1,float *param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_005900f0 {

struct Owner_005900f0 { void FUN_005900f0(float *param_2); };

void Owner_005900f0::FUN_005900f0(float *param_2)
{
    float * param_1 = (float *)this;
    float fVar1;
    float fVar2;
    float fVar3;
    float fVar4;

    fVar1 = (float)(*param_2);
    fVar4 = (float)(fVar1 * *param_1 + param_1[3]);
    param_1[3] = fVar4;
    fVar3 = (float)(fVar1 * param_1[4] + param_1[7]);
    param_1[7] = fVar3;
    fVar2 = (float)(fVar1 * param_1[8] + param_1[0xb]);
    param_1[0xb] = fVar2;
    fVar1 = (float)(param_2[1]);
    fVar4 = (float)(fVar1 * param_1[1] + fVar4);
    param_1[3] = fVar4;
    fVar3 = (float)(fVar1 * param_1[5] + fVar3);
    param_1[7] = fVar3;
    fVar2 = (float)(fVar1 * param_1[9] + fVar2);
    param_1[0xb] = fVar2;
    fVar1 = (float)(param_2[2]);
    param_1[3] = fVar1 * param_1[2] + fVar4;
    param_1[7] = fVar1 * param_1[6] + fVar3;
    param_1[0xb] = fVar1 * param_1[10] + fVar2;
    return;
}

}  // namespace seed_005900f0
