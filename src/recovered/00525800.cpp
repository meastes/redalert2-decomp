// 0x00525800: function not yet identified
//
// Body: 48 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __thiscall FUN_00525800(int param_1,int param_2,undefined4 param_3,undefined4 param_4)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00525800 {

extern void  FUN_00783689(short *param_1, short *param_2);

struct Owner_00525800 { void FUN_00525800(int param_2, undefined4 param_3, undefined4 param_4); };

void Owner_00525800::FUN_00525800(int param_2, undefined4 param_3, undefined4 param_4)
{
    int param_1 = (int)this;
    if (param_2 < *(int *)(param_1 + 0x44)) {
        *(undefined4 *)(*(int *)(param_1 + 0x28 + param_2 * 4) + 100) = param_3;
        FUN_00783689((short *)(*(int *)(param_1 + 0x28 + param_2 * 4) + 0x68), (short *)(param_4));
    }
    return;
}

}  // namespace seed_00525800
