// 0x004a6b10: function not yet identified
//
// Body: 43 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: void __fastcall FUN_004a6b10(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_004a6b10 {

extern undefined4 __stdcall FUN_0069fb20(int param_1, int *param_2);
extern "C" undefined4 DAT_00abd868;

void __fastcall FUN_004a6b10(int param_1)
{
    int iVar1;
    int iVar2;

    iVar1 = (int)(0);
    if (0 < *(int *)(param_1 + 0x10)) {
        iVar2 = (int)(param_1 + 0x14);
        do {
            FUN_0069fb20((int)(&DAT_00abd868), (int *)(iVar2));
            iVar1 = (int)(iVar1 + 1);
            iVar2 = (int)(iVar2 + 4);
        } while (iVar1 < *(int *)(param_1 + 0x10));
    }
    return;
}

}  // namespace seed_004a6b10
