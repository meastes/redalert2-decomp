// 0x006edb60: function not yet identified
//
// Body: 9 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: void __fastcall FUN_006edb60(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_006edb60 {

extern void __fastcall FUN_006ed680(void);

void __fastcall FUN_006edb60(int param_1)
{
    *(undefined1 *)(param_1 + 0x40) = 1;
    FUN_006ed680();
    return;
}

}  // namespace seed_006edb60
