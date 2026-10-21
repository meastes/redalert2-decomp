// 0x006a0600: function not yet identified
//
// Body: 31 bytes (frozen inventory bound).
// Referenced from 6 sites (unconditional call).
// Ghidra prototype: undefined4 * __fastcall FUN_006a0600(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_006a0600 {

extern "C" undefined4 DAT_00abd918;
extern "C" undefined4 DAT_00abe2c8;

undefined4 * __fastcall FUN_006a0600(int param_1)
{
    int iVar1;

    iVar1 = (int)((&DAT_00abe2c8)[param_1]);
    if ((iVar1 >= 0) && (iVar1 < 0x19)) {
        return &DAT_00abd918 + iVar1 * 0x18;
    }
    return (undefined4 *)0x0;
}

}  // namespace seed_006a0600
