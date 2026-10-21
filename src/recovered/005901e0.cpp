// 0x005901e0: function not yet identified
//
// Body: 42 bytes (frozen inventory bound).
// Referenced from 6 sites (unconditional call).
// Ghidra prototype: void __thiscall FUN_005901e0(int param_1,float param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_005901e0 {

struct Owner_005901e0 { void FUN_005901e0(float param_2); };

void Owner_005901e0::FUN_005901e0(float param_2)
{
    int param_1 = (int)this;
    *(float *)(param_1 + 0xc) = param_2 * *(float *)(param_1 + 8) + *(float *)(param_1 + 0xc);
    *(float *)(param_1 + 0x1c) = param_2 * *(float *)(param_1 + 0x18) + *(float *)(param_1 + 0x1c);
    *(float *)(param_1 + 0x2c) = param_2 * *(float *)(param_1 + 0x28) + *(float *)(param_1 + 0x2c);
    return;
}

}  // namespace seed_005901e0
