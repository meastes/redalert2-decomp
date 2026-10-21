// 0x00610830: function not yet identified
//
// Body: 10 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __thiscall FUN_00610830(int param_1,undefined1 param_2)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00610830 {

struct Owner_00610830 { void FUN_00610830(undefined1 param_2); };

void Owner_00610830::FUN_00610830(undefined1 param_2)
{
    int param_1 = (int)this;
    *(undefined1 *)(param_1 + 0xc) = param_2;
    return;
}

}  // namespace seed_00610830
