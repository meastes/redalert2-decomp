// 0x00508850: function not yet identified
//
// Body: 27 bytes (frozen inventory bound).
// Referenced from 1 site (data).
// Ghidra prototype: void __fastcall FUN_00508850(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00508850 {

void __fastcall FUN_00508850(int param_1)
{
    if (*(char *)(*(int *)(param_1 + 0x5a8) + 0xc0a) == '\0') {
        *(undefined4 *)(param_1 + 0x5bc) = 0;
    }
    return;
}

}  // namespace seed_00508850
