// 0x00611560: function not yet identified
//
// Body: 13 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: undefined4 __thiscall FUN_00611560(int param_1,int param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00611560 {

struct Owner_00611560 { undefined4 FUN_00611560(int param_2); };

undefined4 Owner_00611560::FUN_00611560(int param_2)
{
    int param_1 = (int)this;
    return *(undefined4 *)(*(int *)(param_1 + 0x24) + param_2 * 4);
}

}  // namespace seed_00611560
