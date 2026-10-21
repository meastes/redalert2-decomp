// 0x004a6b50: function not yet identified
//
// Body: 60 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: int __fastcall FUN_004a6b50(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_004a6b50 {

extern "C" undefined4 DAT_00a3d290;

int __fastcall FUN_004a6b50(int param_1)
{
    int iVar1;
    int iVar2;

    iVar1 = (int)(*(int *)(DAT_00a3d290 + 0x2264));
    if ((iVar1 != 0) && (iVar2 = 0, 0 < iVar1)) {
        do {
            if ((*(int *)(*(int *)(DAT_00a3d290 + 0x2258) + iVar2 * 4) == param_1) &&
                  (*(int *)(*(int *)(DAT_00a3d290 + 0x2274) + iVar2 * 4) != -1)) {
                return iVar2;
            }
            iVar2 = (int)(iVar2 + 1);
        } while (iVar2 < iVar1);
    }
    return -1;
}

}  // namespace seed_004a6b50
