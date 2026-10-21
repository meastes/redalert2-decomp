// 0x00681690: function not yet identified
//
// Body: 25 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: undefined4 __fastcall FUN_00681690(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00681690 {

extern "C" char DAT_00a40d44;

undefined4 __fastcall FUN_00681690(int param_1)
{
    if ((*(char *)(param_1 + 0x34) != '\0') && (DAT_00a40d44 == '\0')) {
        return 1;
    }
    return 0;
}

}  // namespace seed_00681690
