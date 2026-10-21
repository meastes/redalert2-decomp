// 0x00724a70: function not yet identified
//
// Body: 85 bytes (frozen inventory bound).
// Referenced from 3 sites (unconditional call).
// Ghidra prototype: int __fastcall FUN_00724a70(char *param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00724a70 {

extern undefined4  FUN_007829d3(int param_1);
extern undefined4  FUN_00782b0e(int param_1);

int __fastcall FUN_00724a70(char *param_1)
{
    int iVar1;
    int iVar2;

    iVar2 = (int)(-1);
    iVar1 = (int)(FUN_00782b0e((int)((int)*param_1)));
    if (iVar1 != 0) {
        iVar2 = (int)(FUN_007829d3((int)((int)*param_1)));
        iVar2 = (int)(iVar2 + -0x41);
        iVar1 = (int)(FUN_00782b0e((int)((int)param_1[1])));
        if (iVar1 != 0) {
            iVar1 = (int)(FUN_007829d3((int)((int)param_1[1])));
            return iVar1 + -0x27 + iVar2 * 0x1a;
        }
    }
    return iVar2;
}

}  // namespace seed_00724a70
