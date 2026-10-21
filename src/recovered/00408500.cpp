// 0x00408500: function not yet identified
//
// Body: 29 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: void __fastcall FUN_00408500(int param_1,undefined4 param_2,undefined4 param_3)
// Callees with accepted source:
//   FUN_00407200 -> src/recovered/00407200.cpp
//
// Types and names are Ghidra placeholders (see shared/ghidra_types.hpp);
// rename and retype as the purpose becomes known.
//
// seed-generated: tools/original_target/regenerate_seeds.py may rewrite this file;
// delete this line when editing it by hand.
#include "shared/ghidra_types.hpp"

namespace seed_00408500 {

extern void __fastcall FUN_00407200(void);

void __fastcall FUN_00408500(int param_1, undefined4 param_2, undefined4 param_3)
{
    *(undefined4 *)(param_1 + 0x10) = param_3;
    *(undefined4 *)(param_1 + 0xc) = param_2;
    FUN_00407200();
    *(undefined4 *)(param_1 + 0x14) = 0;
    return;
}

}  // namespace seed_00408500
