// 0x004c8420: function not yet identified
//
// Body: 63 bytes (frozen inventory bound).
// Referenced from 4 sites (data, unconditional call).
// Ghidra prototype: void __thiscall FUN_004c8420(int param_1,uint param_2,undefined4 param_3,undefined4 param_4)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_004c8420 {

struct Callee_006c6530 { undefined4 FUN_006c6530(uint param_2, int *param_3, char param_4); };

struct Owner_004c8420 { void FUN_004c8420(uint param_2, undefined4 param_3, undefined4 param_4); };

void Owner_004c8420::FUN_004c8420(uint param_2, undefined4 param_3, undefined4 param_4)
{
    int param_1 = (int)this;
    int iVar1;

    if (*(char *)(param_1 + 0x578) != '\0') {
        param_2 = (uint)(param_2 & 0xfffffffd | 1);
    }
    iVar1 = (int)(((Callee_006c6530*)(param_1))->FUN_006c6530((uint)(param_2), (int *)(param_3), (char)(param_4)));
    if ((*(char *)(param_1 + 0x578) != '\0') && (iVar1 == 0)) {
        *(undefined1 *)(param_1 + 0x578) = 0;
    }
    return;
}

}  // namespace seed_004c8420
