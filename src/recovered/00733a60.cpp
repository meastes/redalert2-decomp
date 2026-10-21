// 0x00733a60: function not yet identified
//
// Body: 36 bytes (frozen inventory bound).
// Referenced from 7 sites (unconditional call).
// Ghidra prototype: uint __fastcall FUN_00733a60(int param_1)
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00733a60 {

uint __fastcall FUN_00733a60(int param_1)
{
    uint uVar1;

    uVar1 = (uint)(0);
    if (*(char *)(*(int *)(param_1 + 0xa0) + 0x274) != '\0') {
        uVar1 = (uint)(4);
    }
    if (*(char *)(*(int *)(param_1 + 0xa0) + 0x275) != '\0') {
        uVar1 = (uint)(uVar1 | 0xb8);
    }
    return uVar1;
}

}  // namespace seed_00733a60
