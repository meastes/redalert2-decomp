// 0x006d7530: function not yet identified
//
// Body: 18 bytes (frozen inventory bound).
// Referenced from 5 sites (data).
// Ghidra prototype: void __fastcall FUN_006d7530(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_006d7530 {

struct Callee_00632620 { void FUN_00632620(int *param_2); };
extern "C" undefined4 DAT_008324e0;

void __fastcall FUN_006d7530(int param_1)
{
    ((Callee_00632620*)(&DAT_008324e0))->FUN_00632620((int *)(param_1 + 0x1a0));
    return;
}

}  // namespace seed_006d7530
