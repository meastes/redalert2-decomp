// 0x00590320: function not yet identified
//
// Body: 33 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: void __thiscall FUN_00590320(int param_1,float param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00590320 {

struct Owner_00590320 { void FUN_00590320(float param_2); };

void Owner_00590320::FUN_00590320(float param_2)
{
    int param_1 = (int)this;
    *(float *)(param_1 + 8) = param_2 * *(float *)(param_1 + 8);
    *(float *)(param_1 + 0x18) = param_2 * *(float *)(param_1 + 0x18);
    *(float *)(param_1 + 0x28) = param_2 * *(float *)(param_1 + 0x28);
    return;
}

}  // namespace seed_00590320
