// 0x004a6b40: function not yet identified
//
// Body: 11 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: undefined4 __thiscall FUN_004a6b40(int param_1,int param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_004a6b40 {

struct Owner_004a6b40 { undefined4 FUN_004a6b40(int param_2); };

undefined4 Owner_004a6b40::FUN_004a6b40(int param_2)
{
    int param_1 = (int)this;
    return *(undefined4 *)(param_1 + 0x14 + param_2 * 4);
}

}  // namespace seed_004a6b40
