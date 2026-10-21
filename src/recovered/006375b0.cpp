// 0x006375b0: function not yet identified
//
// Body: 30 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: void __thiscall FUN_006375b0(int param_1,int param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_006375b0 {

extern "C" undefined4 DAT_00839848;

struct Owner_006375b0 { void FUN_006375b0(int param_2); };

void Owner_006375b0::FUN_006375b0(int param_2)
{
    int param_1 = (int)this;
    *(int *)(param_1 + 0x4c) = param_2;
    param_2 = (int)(*(int *)(DAT_00839848 + 0x1448) * param_2);
    *(int *)(param_1 + 0x6c) = param_2;
    *(int *)(param_1 + 0x70) = param_2;
    return;
}

}  // namespace seed_006375b0
