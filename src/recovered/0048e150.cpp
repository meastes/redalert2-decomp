// 0x0048e150: function not yet identified
//
// Body: 62 bytes (frozen inventory bound).
// Referenced from 7 sites (unconditional call).
// Ghidra prototype: void __fastcall FUN_0048e150(int param_1)
// Callees with accepted source:
//   FUN_00781d3b -> src/recovered/00781d3b.cpp
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_0048e150 {

extern void  FUN_00781d3b(undefined4 param_1);

void __fastcall FUN_0048e150(int param_1)
{
    int iVar1;
    int iVar2;

    if (*(int *)(param_1 + 0x3c) != 0) {
        iVar2 = (int)(0);
        if (0 < *(int *)(param_1 + 0x40)) {
            do {
                iVar1 = (int)(*(int *)(*(int *)(param_1 + 0x3c) + iVar2 * 4));
                if (iVar1 != 0) {
                    FUN_00781d3b((undefined4)(iVar1));
                }
                iVar2 = (int)(iVar2 + 1);
            } while (iVar2 < *(int *)(param_1 + 0x40));
        }
        FUN_00781d3b((undefined4)(*(undefined4 *)(param_1 + 0x3c)));
    }
    return;
}

}  // namespace seed_0048e150
