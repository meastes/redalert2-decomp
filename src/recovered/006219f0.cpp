// 0x006219f0: function not yet identified
//
// Body: 23 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: int __fastcall FUN_006219f0(uint param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_006219f0 {

extern "C" undefined4 DAT_00a35e04;
extern "C" undefined4 DAT_00a35e10;

int __fastcall FUN_006219f0(uint param_1)
{
    if (param_1 < DAT_00a35e10) {
        return *(int *)(DAT_00a35e04 + param_1 * 4) + 0x24;
    }
    return 0;
}

}  // namespace seed_006219f0
