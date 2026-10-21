// 0x00420d30: function not yet identified
//
// Body: 49 bytes (frozen inventory bound).
// Referenced from 2 sites (unconditional call).
// Ghidra prototype: void __fastcall FUN_00420d30(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// Adjusted from the Ghidra seed by permute_seeds.py (signedness, comparison order) to
// match the original; edit freely, this file is no longer regenerated.
#include "shared/ghidra_types.hpp"

namespace seed_00420d30 {

extern "C" undefined4 DAT_00a40964;
extern "C" int DAT_00a40970;

void __fastcall FUN_00420d30(int param_1)
{
    int iVar1;
    int iVar2;

    if ((param_1 != 0) && (iVar2 = 0, 0 < DAT_00a40970)) {
        do {
            iVar1 = (int)(*(int *)(DAT_00a40964 + iVar2 * 4));
            if (*(int *)(iVar1 + 0xb4) == param_1) {
                *(undefined1 *)(iVar1 + 0x175) = 0;
            }
            iVar2 = (int)(iVar2 + 1);
        } while (iVar2 < DAT_00a40970);
    }
    return;
}

}  // namespace seed_00420d30
