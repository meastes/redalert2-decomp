// 0x00509760: function not yet identified
//
// Body: 65 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: undefined4 __fastcall FUN_00509760(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00509760 {

undefined4 __fastcall FUN_00509760(int param_1)
{
    int iVar1;

    iVar1 = (int)(*(int *)(param_1 + 0x5ac));
    if ((((((iVar1 != 0xb) && (iVar1 != 0xc)) && (iVar1 != 0xd)) && ((iVar1 != 0xe && (iVar1 != 0xf)))
              ) && ((iVar1 != 0x22 && ((iVar1 != 0x23 && (iVar1 != 0x24)))))) &&
          ((iVar1 != 0x14 && (iVar1 != 0x15)))) {
        return 0;
    }
    return 1;
}

}  // namespace seed_00509760
