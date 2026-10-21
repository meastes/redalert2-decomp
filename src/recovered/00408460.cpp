// 0x00408460: function not yet identified
//
// Body: 30 bytes (frozen inventory bound).
// Referenced from 4 sites (unconditional call).
// Ghidra prototype: int __thiscall FUN_00408460(int param_1,int param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00408460 {

struct Owner_00408460 { int FUN_00408460(int param_2, int unused_1); };

int Owner_00408460::FUN_00408460(int param_2, int unused_1)
{
    int param_1 = (int)this;
    return (*(int *)(param_1 + 0x14) * param_2) / 1000;
}

}  // namespace seed_00408460
