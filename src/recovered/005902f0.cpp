// 0x005902f0: function not yet identified
//
// Body: 33 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: void __thiscall FUN_005902f0(int param_1,float param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_005902f0 {

struct Owner_005902f0 { void FUN_005902f0(float param_2); };

void Owner_005902f0::FUN_005902f0(float param_2)
{
    int param_1 = (int)this;
    *(float *)(param_1 + 4) = param_2 * *(float *)(param_1 + 4);
    *(float *)(param_1 + 0x14) = param_2 * *(float *)(param_1 + 0x14);
    *(float *)(param_1 + 0x24) = param_2 * *(float *)(param_1 + 0x24);
    return;
}

}  // namespace seed_005902f0
