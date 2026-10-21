// 0x006a06d0: function not yet identified
//
// Body: 10 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: int __fastcall FUN_006a06d0(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_006a06d0 {

extern "C" undefined4 DAT_00abe370;

int __fastcall FUN_006a06d0(int param_1)
{
    return (param_1 - DAT_00abe370) + 1;
}

}  // namespace seed_006a06d0
