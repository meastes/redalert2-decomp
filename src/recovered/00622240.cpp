// 0x00622240: function not yet identified
//
// Body: 10 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: float10 __thiscall FUN_00622240(int param_1,int param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00622240 {

struct Owner_00622240 { float10 FUN_00622240(int param_2); };

float10 Owner_00622240::FUN_00622240(int param_2)
{
    int param_1 = (int)this;
    return (float10)*(float *)(param_1 + param_2 * 4);
}

}  // namespace seed_00622240
