// 0x00611440: function not yet identified
//
// Body: 36 bytes (frozen inventory bound).
// Referenced from 0 sites.
// Ghidra prototype: void __fastcall FUN_00611440(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00611440 {

void __fastcall FUN_00611440(int param_1)
{
    int iVar1;
    int iVar2;
    int iVar3;

    iVar1 = (int)(*(int *)(param_1 + 0x10));
    iVar3 = (int)(0);
    if (0 < iVar1) {
        do {
            iVar2 = (int)(*(int *)(*(int *)(*(int *)(param_1 + 4) + iVar3 * 4) + 4));
            if (*(char *)(iVar2 + 0xc) == '\x02') {
                *(undefined1 *)(iVar2 + 0xc) = 0x1d;
            }
            iVar3 = (int)(iVar3 + 1);
        } while (iVar3 < iVar1);
    }
    return;
}

}  // namespace seed_00611440
