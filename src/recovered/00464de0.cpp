// 0x00464de0: function not yet identified
//
// Body: 23 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: int __fastcall FUN_00464de0(uint param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00464de0 {

extern "C" undefined4 DAT_00a35cf4;
extern "C" undefined4 DAT_00a35d00;

int __fastcall FUN_00464de0(uint param_1)
{
    if (param_1 < DAT_00a35d00) {
        return *(int *)(DAT_00a35cf4 + param_1 * 4) + 0x24;
    }
    return 0;
}

}  // namespace seed_00464de0
