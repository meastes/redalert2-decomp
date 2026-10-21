// 0x00434940: function not yet identified
//
// Body: 20 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: int __fastcall FUN_00434940(int *param_1,int param_2,int param_3)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00434940 {

int __fastcall FUN_00434940(int *param_1, int param_2, int param_3)
{
    int iVar1;

    iVar1 = (int)((**(code **)(*param_1 + 0x70))());
    return iVar1 * param_2 * param_3;
}

}  // namespace seed_00434940
